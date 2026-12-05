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
    // Проверка текста и даты. Пустой заголовок разрешён для совместимости со старыми файлами.
    return is_valid_text(title) && is_valid_text(description) &&
           is_valid_creation_date(created_date) && is_valid_creation_date(scheduled_date);
}

// Возвращает 0 при отрицательном ID или повторе назначенного ID.
static int minimum_next_id(const std::vector<Note>& notes, const std::vector<Task>& tasks,
                           std::unordered_set<int>& used_ids)
{
    int largest_id = 0;
    const auto collect_id = [&](const Note& entry)
    {
        const int id = entry.get_id();
        if (id == 0) // Проверка на старую запись без ID.
        {
            return true;
        }
        if (id < 0 || !used_ids.insert(id).second) // Проверка на отрицательный или повторяющийся ID.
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

    // Проверка предела: если большее число не помещается в int, оставляем счётчик исчерпанным.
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
    if (filename.filename().empty()) // Проверка, что в пути указано имя файла.
    {
        return false;
    }

    std::filesystem::path temporary_directory;
    std::error_code error;
    // Отдельная папка резервирует место для черновика этого сохранения.
    for (std::size_t suffix = 0; ; ++suffix) // Перебираем номера до свободной папки.
    {
        temporary_directory = filename;
        temporary_directory += ".tmp-" + std::to_string(suffix);
        if (std::filesystem::create_directory(temporary_directory, error)) // Проверка, что папка создана.
        {
            break;
        }
        if (error && error != std::errc::file_exists) // Проверка ошибки, которую смена номера не исправит.
        {
            return false;
        }
    }

    const std::filesystem::path temporary_file = temporary_directory / "data.json";
    std::ofstream file{temporary_file};
    file << text << '\n';
    file.close();

    bool saved = false;
    if (file) // Проверка, что открытие, запись и закрытие файла прошли без ошибок.
    {
        std::filesystem::rename(temporary_file, filename, error);
        saved = !error; // Проверка, что временный файл заменил основной.
    }

    std::filesystem::remove(temporary_file, error);
    std::filesystem::remove(temporary_directory, error);
    return saved;
}

bool AppData::save(const std::string& filename) const
{
    if (filename.empty() || !is_valid_text(filename)) // Проверка пустого пути и нулевого символа в нём.
    {
        return false;
    }

    std::unordered_set<int> used_ids;
    const int required_next_id = minimum_next_id(notes, tasks, used_ids);
    if (required_next_id == 0 || next_id < required_next_id) // Проверка списка ID и общего счётчика.
    {
        return false;
    }

    json data = json::object();
    data["next_id"] = next_id;
    data["notes"] = json::array();
    data["tasks"] = json::array();

    for (const Note& note : notes) // Проверяем и добавляем все заметки в JSON.
    {
        if (!is_valid_record_fields(note.get_title(), note.get_description(),
                                    note.get_created_date(), note.get_scheduled_date())) // Проверка полей заметки до записи в файл.
        {
            return false;
        }
        data["notes"].push_back(note_to_json(note));
    }

    for (const Task& task : tasks) // Проверяем и добавляем все задачи в JSON.
    {
        if (!is_valid_record_fields(task.get_title(), task.get_description(),
                                    task.get_created_date(), task.get_scheduled_date())) // Проверка полей задачи до записи в файл.
        {
            return false;
        }
        json task_data = note_to_json(task);
        task_data["done"] = task.is_done();
        task_data["deadline"] = nullptr;

        const Deadline& deadline = task.get_deadline();
        if (!deadline.date.empty()) // Проверка, что у задачи задан срок. Иначе в JSON остаётся null.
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
    catch (const json::exception&) // Например, JSON не может записать строку с ошибкой кодировки.
    {
        return false;
    }
}

static bool is_valid_id(const json& value, int minimum)
{
    // Проверка, что ID целый, не меньше минимума и помещается в int.
    return value.is_number_integer() && value >= minimum &&
           value <= std::numeric_limits<int>::max();
}

bool AppData::load(const std::string& filename)
{
    if (filename.empty() || !is_valid_text(filename)) // Проверка пустого пути и нулевого символа в нём.
    {
        return false;
    }

    std::ifstream file{filename};
    if (!file) // Проверка, что файл удалось открыть для чтения.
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
            !saved_notes.is_array() || !saved_tasks.is_array()) // Проверка чтения, счётчика и двух массивов.
        {
            return false;
        }

        std::vector<Note> loaded_notes;
        for (const json& entry : saved_notes) // Читаем все заметки во временный список.
        {
            const json& id = entry.at("id");
            if (!is_valid_id(id, 0)) // Проверка ID заметки. Ноль допустим для записи без номера.
            {
                return false;
            }

            const std::string title = entry.at("title").get<std::string>();
            const std::string description = entry.at("description").get<std::string>();
            const std::string created_date = entry.at("created_date").get<std::string>();
            const std::string scheduled_date = entry.value("scheduled_date", std::string{});
            if (!is_valid_record_fields(title, description, created_date, scheduled_date)) // Проверка текста и дат заметки.
            {
                return false;
            }
            loaded_notes.emplace_back(title, description, id.get<int>(), created_date, scheduled_date);
        }

        std::vector<Task> loaded_tasks;
        for (const json& entry : saved_tasks) // Читаем все задачи во временный список.
        {
            const json& id = entry.at("id");
            if (!is_valid_id(id, 0)) // Проверка ID задачи. Ноль допустим для записи без номера.
            {
                return false;
            }

            const std::string title = entry.at("title").get<std::string>();
            const std::string description = entry.at("description").get<std::string>();
            const std::string created_date = entry.at("created_date").get<std::string>();
            const std::string scheduled_date = entry.value("scheduled_date", std::string{});
            if (!is_valid_record_fields(title, description, created_date, scheduled_date)) // Проверка текста и дат задачи.
            {
                return false;
            }
            Task& task = loaded_tasks.emplace_back(title, description, id.get<int>(), created_date, scheduled_date);

            if (entry.at("done").get<bool>()) // Проверка, отмечена ли задача как выполненная.
            {
                task.mark_done();
            }

            const json& deadline = entry.at("deadline");
            if (!deadline.is_null()) // Проверка, что для этой задачи сохранён срок.
            {
                const std::string date = deadline.at("date").get<std::string>();
                const std::string time = deadline.at("time").get<std::string>();
                if (date.empty() || !task.set_deadline(date, time)) // Проверка непустой даты и корректного срока.
                {
                    return false;
                }
            }
        }

        std::unordered_set<int> used_ids;
        const int required_next_id = minimum_next_id(loaded_notes, loaded_tasks, used_ids);
        if (required_next_id == 0) // Проверка отрицательных и повторяющихся ID в обоих списках.
        {
            return false;
        }
        // Если счётчик в файле отстал, используем первый свободный ID после записей.
        int loaded_next_id = std::max(saved_next_id.get<int>(), required_next_id);
        int free_id = 1;
        const int max_id = std::numeric_limits<int>::max();
        const auto assign_missing_id = [&](Note& entry)
        {
            if (entry.id != 0) // Проверка, что у записи уже есть ID.
                return true;

            if (loaded_next_id < max_id)
            {
                entry.id = loaded_next_id++;
            }
            else
            {
                // Если счётчик исчерпан, ищем свободный номер среди пропусков.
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
    catch (const json::exception&) // Например, файл содержит неверный JSON, пропущенное поле или неверный тип.
    {
        return false;
    }
}
