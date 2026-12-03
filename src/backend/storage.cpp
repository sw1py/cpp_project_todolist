#include "storage.h"
#include "json.hpp"

#include <algorithm>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <limits>
#include <system_error>

using json = nlohmann::json;

// Возвращает 0 при отрицательном ID или повторе назначенного ID.
static int minimum_next_id(const std::vector<Note>& notes, const std::vector<Task>& tasks)
{
    std::vector<int> ids;
    for (const Note& note : notes)
    {
        ids.push_back(note.get_id());
    }
    for (const Task& task : tasks)
    {
        ids.push_back(task.get_id());
    }
    std::sort(ids.begin(), ids.end());

    int largest_id = 0;
    for (int id : ids)
    {
        // ID 0 используется как заглушка для записей без назначенного номера.
        if (id == 0)
        {
            continue;
        }
        if (id <= largest_id)
        {
            return 0;
        }
        largest_id = id;
    }

    return largest_id == std::numeric_limits<int>::max() ? largest_id : largest_id + 1;
}

static json note_to_json(const Note& note)
{
    json note_data = json::object();
    note_data["id"] = note.get_id();
    note_data["created_date"] = note.get_created_date();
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
    // Отдельная папка резервирует место для черновика этого сохранения.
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

bool save_data(const std::string& filename, const std::vector<Note>& notes,
               const std::vector<Task>& tasks, int next_id)
{
    const int required_next_id = minimum_next_id(notes, tasks);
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
        data["notes"].push_back(note_to_json(note));
    }

    for (const Task& task : tasks)
    {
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
    catch (const json::exception&)
    {
        return false;
    }
}

static bool is_valid_id(const json& value, int minimum)
{
    return value.is_number_integer() && value >= minimum &&
           value <= std::numeric_limits<int>::max();
}

bool load_data(const std::string& filename, std::vector<Note>& notes,
               std::vector<Task>& tasks, int& next_id)
{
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
            loaded_notes.emplace_back(title, description, id.get<int>(), created_date);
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
            Task& task = loaded_tasks.emplace_back(title, description, id.get<int>(), created_date);

            if (entry.at("done").get<bool>())
            {
                task.mark_done();
            }

            const json& deadline = entry.at("deadline");
            if (!deadline.is_null())
            {
                const std::string date = deadline.at("date").get<std::string>();
                const std::string time = deadline.at("time").get<std::string>();
                task.set_deadline(date, time);
            }
        }

        const int required_next_id = minimum_next_id(loaded_notes, loaded_tasks);
        if (required_next_id == 0)
        {
            return false;
        }
        const int loaded_next_id = std::max(saved_next_id.get<int>(), required_next_id);
        notes.swap(loaded_notes);
        tasks.swap(loaded_tasks);
        next_id = loaded_next_id;
        return true;
    }
    catch (const json::exception&)
    {
        return false;
    }
}
