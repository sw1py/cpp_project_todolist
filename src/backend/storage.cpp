#include "storage.h"
#include "json.hpp"

#include <algorithm>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <limits>
#include <system_error>
#include <unordered_set>

using json = nlohmann::json;

static bool is_valid_record_fields(const std::string& title, const std::string& description,
                                   const std::string& created_date, const std::string& scheduled_date)
{
    // В старых файлах встречаются записи без заголовка.
    return is_valid_text(title) && is_valid_text(description) &&
           is_valid_creation_date(created_date) && is_valid_creation_date(scheduled_date);
}

// Ноль здесь означает, что в списках есть неверный или повторный ID.
static int minimum_next_id(const std::vector<Note>& notes, const std::vector<Task>& tasks,
                           std::unordered_set<int>& used_ids)
{
    int largest_id = 0;
    const auto collect_id = [&](const Note& entry)
    {
        const int id = entry.get_id();
        if (id == 0) // Старой записи номер выдадим позже.
        {
            return true;
        }
        if (id < 0 || !used_ids.insert(id).second)
        {
            return false;
        }
        largest_id = std::max(largest_id, id);
        return true;
    };
    for (const Note& note : notes)
    {
        if (!collect_id(note))
            return 0;
    }
    for (const Task& task : tasks)
    {
        if (!collect_id(task))
            return 0;
    }

    // На пределе оставляем счётчик как есть: больше в int не влезет.
    return largest_id == std::numeric_limits<int>::max() ? largest_id : largest_id + 1;
}

static json note_to_json(const Note& note)
{
    json note_data = json::object();
    note_data["id"] = note.get_id();
    note_data["created_date"] = note.get_created_date();
    const std::string scheduled_date = note.get_scheduled_date();
    if (!scheduled_date.empty())
    {
        note_data["scheduled_date"] = scheduled_date;
    }
    note_data["title"] = note.get_title();
    note_data["description"] = note.get_description();
    return note_data;
}

static bool write_save_file(const std::filesystem::path& filename, const std::string& text)
{
    if (filename.filename().empty())
    {
        return false;
    }

    std::filesystem::path temporary_directory;
    std::error_code error;
    // Сначала пишу черновик, чтобы не потерять старый файл при ошибке
    for (std::size_t suffix = 0; ; ++suffix)
    {
        temporary_directory = filename;
        temporary_directory += ".tmp-" + std::to_string(suffix);
        if (std::filesystem::create_directory(temporary_directory, error))
        {
            break;
        }
        if (error && error != std::errc::file_exists)
        {
            return false;
        }
    }

    const std::filesystem::path temporary_file = temporary_directory / "data.json";
    std::ofstream file{temporary_file};
    file << text << '\n';
    file.close();

    bool saved = false;
    if (file)
    {
        std::filesystem::rename(temporary_file, filename, error);
        saved = !error;
    }

    std::filesystem::remove(temporary_file, error);
    std::filesystem::remove(temporary_directory, error);
    return saved;
}

bool AppData::save(const std::string& filename) const
{
    if (filename.empty() || !is_valid_text(filename))
    {
        return false;
    }

    std::unordered_set<int> used_ids;
    const int required_next_id = minimum_next_id(notes, tasks, used_ids);
    if (required_next_id == 0 || next_id < required_next_id)
    {
        return false;
    }

    json data = json::object();
    data["next_id"] = next_id;
    data["notes"] = json::array();
    data["tasks"] = json::array();

    for (const Note& note : notes)
    {
        if (!is_valid_record_fields(note.get_title(), note.get_description(),
                                    note.get_created_date(), note.get_scheduled_date()))
        {
            return false;
        }
        data["notes"].push_back(note_to_json(note));
    }

    for (const Task& task : tasks)
    {
        if (!is_valid_record_fields(task.get_title(), task.get_description(),
                                    task.get_created_date(), task.get_scheduled_date()))
        {
            return false;
        }
        json task_data = note_to_json(task);
        task_data["done"] = task.is_done();
        task_data["deadline"] = nullptr;

        const Deadline& deadline = task.get_deadline();
        if (!deadline.date.empty())
        {
            json deadline_data = json::object();
            deadline_data["date"] = deadline.date;
            deadline_data["time"] = deadline.time;
            task_data["deadline"] = deadline_data;
        }

        data["tasks"].push_back(task_data);
    }

    try
    {
        return write_save_file(filename, data.dump(2));
    }
    catch (const json::exception&) // Например, строка оказалась с битой кодировкой.
    {
        return false;
    }
}

static bool is_valid_id(const json& value, int minimum)
{
    return value.is_number_integer() && value >= minimum &&
           value <= std::numeric_limits<int>::max();
}

bool AppData::load(const std::string& filename)
{
    if (filename.empty() || !is_valid_text(filename))
    {
        return false;
    }

    std::ifstream file{filename};
    if (!file)
    {
        return false;
    }

    try
    {
        const json data = json::parse(file);
        const json& saved_next_id = data.at("next_id");
        const json& saved_notes = data.at("notes");
        const json& saved_tasks = data.at("tasks");
        if (file.bad() || !is_valid_id(saved_next_id, 1) ||
            !saved_notes.is_array() || !saved_tasks.is_array())
        {
            return false;
        }

        std::vector<Note> loaded_notes;
        for (const json& entry : saved_notes)
        {
            const json& id = entry.at("id");
            if (!is_valid_id(id, 0))
            {
                return false;
            }

            const std::string title = entry.at("title").get<std::string>();
            const std::string description = entry.at("description").get<std::string>();
            const std::string created_date = entry.at("created_date").get<std::string>();
            const std::string scheduled_date = entry.value("scheduled_date", std::string{});
            if (!is_valid_record_fields(title, description, created_date, scheduled_date))
            {
                return false;
            }
            loaded_notes.emplace_back(title, description, id.get<int>(), created_date, scheduled_date);
        }

        std::vector<Task> loaded_tasks;
        for (const json& entry : saved_tasks)
        {
            const json& id = entry.at("id");
            if (!is_valid_id(id, 0))
            {
                return false;
            }

            const std::string title = entry.at("title").get<std::string>();
            const std::string description = entry.at("description").get<std::string>();
            const std::string created_date = entry.at("created_date").get<std::string>();
            const std::string scheduled_date = entry.value("scheduled_date", std::string{});
            if (!is_valid_record_fields(title, description, created_date, scheduled_date))
            {
                return false;
            }
            Task& task = loaded_tasks.emplace_back(title, description, id.get<int>(), created_date, scheduled_date);

            if (entry.at("done").get<bool>())
            {
                task.mark_done();
            }

            const json& deadline = entry.at("deadline");
            if (!deadline.is_null())
            {
                const std::string date = deadline.at("date").get<std::string>();
                const std::string time = deadline.at("time").get<std::string>();
                if (date.empty() || !task.set_deadline(date, time))
                {
                    return false;
                }
            }
        }

        std::unordered_set<int> used_ids;
        const int required_next_id = minimum_next_id(loaded_notes, loaded_tasks, used_ids);
        if (required_next_id == 0)
        {
            return false;
        }
        // Если счётчик отстал, начинаю после самого большого
        int loaded_next_id = std::max(saved_next_id.get<int>(), required_next_id);
        int free_id = 1;
        const int max_id = std::numeric_limits<int>::max();
        const auto assign_missing_id = [&](Note& entry)
        {
            if (entry.id != 0)
                return true;

            if (loaded_next_id < max_id)
            {
                entry.id = loaded_next_id++;
            }
            else
            {
                // Счётчик упёрся в потолок. Ищу хоть какой-то свободный
                while (used_ids.count(free_id) != 0)
                {
                    if (free_id == max_id)
                        return false;
                    ++free_id;
                }
                entry.id = free_id;
            }
            used_ids.insert(entry.id);
            return true;
        };
        for (Note& note : loaded_notes)
        {
            if (!assign_missing_id(note))
                return false;
        }
        for (Task& task : loaded_tasks)
        {
            if (!assign_missing_id(task))
                return false;
        }
        notes.swap(loaded_notes);
        tasks.swap(loaded_tasks);
        next_id = loaded_next_id;
        return true;
    }
    catch (const json::exception&) // Сюда попадут битый JSON, пропущенные поля и поля не того типа.
    {
        return false;
    }
}
