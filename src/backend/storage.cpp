#include "storage.h"
#include "json.hpp"

#include <algorithm>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <limits>
#include <system_error>

using json = nlohmann::json;

static bool is_valid_record_fields(const std::string& title, const std::string& description,
                                   const std::string& created_date)
{
    return is_valid_title(title) && is_valid_text(description) && is_valid_creation_date(created_date);
}

// Возвращает 0 при неположительном или повторяющемся ID.
static int minimum_next_id(const std::vector<Note>& notes, const std::vector<Task>& tasks)
{
    std::vector<int> ids;
    for (const Note& note : notes) // Собираем ID всех заметок.
    {
        ids.push_back(note.get_id());
    }
    for (const Task& task : tasks) // Добавляем ID всех задач к общему списку.
    {
        ids.push_back(task.get_id());
    }
    std::sort(ids.begin(), ids.end());

    int largest_id = 0;
    for (int id : ids) // Проверяем отсортированные ID по порядку.
    {
        if (id <= largest_id)
        {
            return 0;
        }
        largest_id = id;
    }

    // Проверка предела: если большее число не помещается в int, оставляем счётчик исчерпанным.
    return largest_id == std::numeric_limits<int>::max() ? largest_id : largest_id + 1;
}

static json note_to_json(const Note& note)
{
    json note_data = json::object();
    note_data["category"] = note.get_category();
    note_data["id"] = note.get_id();
    note_data["created_date"] = note.get_created_date();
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

    const int required_next_id = minimum_next_id(notes, tasks);
    if (required_next_id == 0 || next_id < required_next_id) // Проверка списка ID и общего счётчика.
    {
        return false;
    }

    json data = json::object();
    data["next_id"] = next_id;
    data["custom_categories"] = custom_categories;
    data["notes"] = json::array();
    data["tasks"] = json::array();

    AppData checked_categories;
    for (const std::string& category : custom_categories)
        if (!checked_categories.add_category(category) || checked_categories.custom_categories.back() != category) return false;
    const auto categories = all_categories();

    for (const Note& note : notes) // Проверяем и добавляем все заметки в JSON.
    {
        if (!is_valid_record_fields(note.get_title(), note.get_description(),
                                    note.get_created_date())) // Проверка полей заметки до записи в файл.
        {
            return false;
        }
        if (!note.get_category().empty() && std::find(categories.begin(), categories.end(), note.get_category()) == categories.end()) return false;
        data["notes"].push_back(note_to_json(note));
    }

    for (const Task& task : tasks) // Проверяем и добавляем все задачи в JSON.
    {
        if (!is_valid_record_fields(task.get_title(), task.get_description(),
                                    task.get_created_date())) // Проверка полей задачи до записи в файл.
        {
            return false;
        }
        if (!task.get_category().empty() && std::find(categories.begin(), categories.end(), task.get_category()) == categories.end()) return false;
        if (task.is_done() != is_valid_deadline(task.get_completed())) return false;
        json task_data = note_to_json(task);
        task_data["important"] = task.is_important();
        task_data["completed"] = nullptr;
        if (task.is_done())
            task_data["completed"] = {{"date", task.get_completed().date}, {"time", task.get_completed().time}};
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

static bool is_valid_id(const json& value)
{
    return value.is_number_integer() && value >= 1 &&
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
        // at() требует наличия полей. По размеру проверяем, что лишних полей нет.
        const json& saved_next_id = data.at("next_id");
        const json& saved_notes = data.at("notes");
        const json& saved_tasks = data.at("tasks");
        if (file.bad() || data.size() != 4 || !is_valid_id(saved_next_id) ||
            !saved_notes.is_array() || !saved_tasks.is_array())
        {
            return false;
        }

        AppData loaded;
        const json& saved_categories = data.at("custom_categories");
        if (!saved_categories.is_array()) return false;
        for (const auto& item : saved_categories)
        {
            std::string name = item.get<std::string>();
            if (!loaded.add_category(name) || loaded.custom_categories.back() != name) return false;
        }
        const auto categories = loaded.all_categories();
        std::vector<Note> loaded_notes;
        for (const json& entry : saved_notes) // Читаем все заметки во временный список.
        {
            const json& id = entry.at("id");
            if (entry.size() != 5 || !is_valid_id(id)) // У заметки ровно четыре поля.
            {
                return false;
            }

            const std::string title = entry.at("title").get<std::string>();
            const std::string description = entry.at("description").get<std::string>();
            const std::string created_date = entry.at("created_date").get<std::string>();
            if (!is_valid_record_fields(title, description, created_date)) // Проверка текста и даты заметки.
            {
                return false;
            }
            std::string category = entry.at("category").get<std::string>();
            if (!category.empty() && std::find(categories.begin(), categories.end(), category) == categories.end()) return false;
            loaded_notes.emplace_back(title, description, id.get<int>(), created_date);
            loaded_notes.back().set_category(category);
        }

        std::vector<Task> loaded_tasks;
        for (const json& entry : saved_tasks) // Читаем все задачи во временный список.
        {
            const json& id = entry.at("id");
            if (entry.size() != 9 || !is_valid_id(id)) // У задачи ещё два поля: done и deadline.
            {
                return false;
            }

            const std::string title = entry.at("title").get<std::string>();
            const std::string description = entry.at("description").get<std::string>();
            const std::string created_date = entry.at("created_date").get<std::string>();
            if (!is_valid_record_fields(title, description, created_date)) // Проверка текста и даты задачи.
            {
                return false;
            }
            Task& task = loaded_tasks.emplace_back(title, description, id.get<int>(), created_date);

            std::string category = entry.at("category").get<std::string>();
            if (!category.empty() && std::find(categories.begin(), categories.end(), category) == categories.end()) return false;
            task.set_category(category);
            task.set_important(entry.at("important").get<bool>());
            bool done = entry.at("done").get<bool>();
            const json& completed = entry.at("completed");
            if (done)
            {
                if (completed.size() != 2 || !task.mark_done({completed.at("date").get<std::string>(), completed.at("time").get<std::string>()})) return false;
            }
            else if (!completed.is_null()) return false;

            const json& deadline = entry.at("deadline");
            if (!deadline.is_null()) // Проверка, что для этой задачи сохранён срок.
            {
                const std::string date = deadline.at("date").get<std::string>();
                const std::string time = deadline.at("time").get<std::string>();
                if (deadline.size() != 2 || date.empty() || !task.set_deadline(date, time))
                {
                    return false;
                }
            }
        }

        const int required_next_id = minimum_next_id(loaded_notes, loaded_tasks);
        const int loaded_next_id = saved_next_id.get<int>();
        if (required_next_id == 0 || loaded_next_id < required_next_id)
        {
            return false;
        }
        notes.swap(loaded_notes);
        tasks.swap(loaded_tasks);
        custom_categories.swap(loaded.custom_categories);
        next_id = loaded_next_id;
        return true;
    }
    catch (const json::exception&) // Например, файл содержит неверный JSON, пропущенное поле или неверный тип.
    {
        return false;
    }
}

std::vector<std::string> AppData::all_categories() const
{
    std::vector<std::string> result = {"Работа", "Учёба", "Личное", "Хобби"};
    result.insert(result.end(), custom_categories.begin(), custom_categories.end());
    return result;
}

bool AppData::add_category(const std::string& name)
{
    size_t first = name.find_first_not_of(" \t\r\n");
    size_t last = name.find_last_not_of(" \t\r\n");
    if (first == std::string::npos) return false;
    std::string clean = name.substr(first, last - first + 1);
    if (!is_valid_text(clean) || clean.size() > 60) return false;
    auto categories = all_categories();
    if (std::find(categories.begin(), categories.end(), clean) != categories.end()) return false;
    custom_categories.push_back(clean);
    return true;
}

bool AppData::set_record_category(int id, const std::string& category)
{
    auto categories = all_categories();
    if (!category.empty() && std::find(categories.begin(), categories.end(), category) == categories.end()) return false;
    for (Note& note : notes) if (note.get_id() == id) { note.set_category(category); return true; }
    for (Task& task : tasks) if (task.get_id() == id) { task.set_category(category); return true; }
    return false;
}

bool AppData::rename_category(const std::string& old_name, const std::string& new_name)
{
    auto it = std::find(custom_categories.begin(), custom_categories.end(), old_name);
    if (it == custom_categories.end()) return false;
    size_t index = it - custom_categories.begin();
    if (!add_category(new_name)) return false;
    std::string clean = custom_categories.back();
    custom_categories.pop_back();
    custom_categories[index] = clean;
    for (Note& note : notes) if (note.get_category() == old_name) note.set_category(clean);
    for (Task& task : tasks) if (task.get_category() == old_name) task.set_category(clean);
    return true;
}

bool AppData::remove_category(const std::string& name)
{
    auto it = std::find(custom_categories.begin(), custom_categories.end(), name);
    if (it == custom_categories.end()) return false;
    custom_categories.erase(it);
    for (Note& note : notes) if (note.get_category() == name) note.set_category("");
    for (Task& task : tasks) if (task.get_category() == name) task.set_category("");
    return true;
}

bool AppData::remove_record(int id)
{
    if (remove_note(notes, id)) // Сначала ищем среди заметок.
    {
        return true;
    }
    return remove_task(tasks, id);
}

bool AppData::complete_task(int id)
{
    Task* task = find_task_by_id(tasks, id);
    if (!task || task->is_done()) // Проверка, что задача есть и ещё не выполнена.
    {
        return false;
    }
    return task->mark_done(current_moment());
}

int AppData::record_index(int id, bool is_task) const
{
    if (is_task)
    {
        for (std::size_t i = 0; i < tasks.size(); ++i) // Ищем задачу с нужным ID.
        {
            if (tasks[i].get_id() == id)
                return static_cast<int>(i);
        }
        return -1;
    }

    for (std::size_t i = 0; i < notes.size(); ++i) // Ищем заметку с нужным ID.
    {
        if (notes[i].get_id() == id)
            return static_cast<int>(i);
    }
    return -1;
}
