#include "gui_storage.h"
#include <filesystem>
#include <stdexcept>

namespace
{
    // Удаляем только записи, совпадающие с примерами из предыдущей сборки.
    bool remove_old_examples(AppData& data)
    {
        if (data.next_id < 9)
        {
            return false;
        }

        struct Example
        {
            int id;
            const char* title;
            const char* description;
            const char* time;
            bool done;
        };
        const Example examples[] = {
            {1, "Проверить сборку", "Собрать проект на Mac и проверить главное окно.", "23:59", false},
            {2, "Обновить список задач", "Добавить задачи из обсуждения команды.", "", true},
            {4, "Подготовить отчёт", "Описать экраны приложения.", "18:00", false},
            {5, "Показать макет команде", "Проверить переходы между экранами.", "15:00", false},
            {6, "Сдать практикум", "Собрать материалы для показа.", "12:00", false},
            {7, "Подготовить демонстрацию", "", "16:00", false},
            {8, "Проверить замечания", "", "10:00", false}
        };

        bool removed = false;
        for (const Example& example : examples)
        {
            const Task* task = find_task_by_id(data.tasks, example.id);
            if (task && task->get_scheduled_date().empty() && task->get_title() == example.title &&
                task->get_description() == example.description && task->is_done() == example.done &&
                task->get_deadline().time == example.time &&
                (task->get_deadline().date.empty() ||
                 task->get_deadline().date == task->get_created_date()))
            {
                remove_task(data.tasks, example.id);
                removed = true;
            }
        }

        for (const Note& note : data.notes)
        {
            if (note.get_id() == 3 && note.get_scheduled_date().empty() &&
                note.get_title() == "Идеи для проекта" &&
                note.get_description() == "Оставить в карточке заголовок и поле для текста.")
            {
                remove_note(data.notes, 3);
                return true;
            }
        }
        return removed;
    }
}

AppData load_gui_data(const std::string& filename)
{
    AppData data;
    const std::filesystem::path path{filename};
    if (std::filesystem::exists(path))
    {
        if (!data.load(filename))
        {
            throw std::runtime_error("Не удалось прочитать файл задач:\n" + filename);
        }
        if (remove_old_examples(data) && !data.save(filename))
        {
            throw std::runtime_error("Не удалось обновить файл задач:\n" + filename);
        }
        return data;
    }

    if (path.has_parent_path())
    {
        std::filesystem::create_directories(path.parent_path());
    }

    if (!data.save(filename))
    {
        throw std::runtime_error("Не удалось создать файл задач:\n" + filename);
    }
    return data;
}
