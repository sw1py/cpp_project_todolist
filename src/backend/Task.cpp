#include "Task.h"

#include <limits>
#include <algorithm>

Task::Task(const std::string& task_name, const std::string& task_description,
           int task_id, const std::string& creation_date, const std::string& scheduled_date)
    : Note(task_name, task_description, task_id, creation_date, scheduled_date)
{
}

bool Task::is_done() const
{
    return done;
}

void Task::mark_done()
{
    done = true;
}

void Task::mark_undone()
{
    done = false;
}

bool Task::set_deadline(const std::string& date, const std::string& time)
{
    if (date.empty() && time.empty()) // Проверка, что пользователь снимает срок.
    {
        remove_deadline();
        return true;
    }

    const Deadline new_deadline{date, time};
    if (!is_valid_deadline(new_deadline)) // Проверка даты и времени нового срока.
    {
        return false;
    }

    deadline = new_deadline;
    return true;
}

void Task::remove_deadline()
{
    deadline = {};
}

const Deadline& Task::get_deadline() const
{
    return deadline;
}

Task* find_task_by_id(std::vector<Task>& tasks, int id)
{
    if (id <= 0) // Проверка, что передан назначенный ID.
    {
        return nullptr;
    }

    for (Task& task : tasks) // Поиск по списку задач.
    {
        if (task.get_id() == id) // Проверка совпадения ID.
        {
            return &task;
        }
    }

    return nullptr;
}

static std::string deadline_key(const Deadline& deadline)
{
    // 05.12.2026 09:00 превращаются в "2026120509:00".
    return deadline.date.substr(6, 4) +  // год
           deadline.date.substr(3, 2) +  // месяц
           deadline.date.substr(0, 2) +  // день
           deadline.time;
}

std::vector<Task> upcoming_tasks(const std::vector<Task>& tasks,
                                 unsigned int limit, const Deadline& now)
{
    std::vector<Task> result;

    if (!is_valid_deadline(now)) // Проверка даты и времени, от которых ищем ближайшие сроки.
    {
        return result;
    }

    const std::string now_key = deadline_key(now);

    for (const Task& task : tasks) // Просматриваем все задачи.
    {
        const Deadline& deadline = task.get_deadline();

        if (!task.is_done() && task.get_id() > 0 &&
            is_valid_deadline(deadline) && deadline_key(deadline) >= now_key) // Открытая задача с ID и непросроченным сроком.
        {
            result.push_back(task);
        }
    }

    std::stable_sort(result.begin(), result.end(),
        [](const Task& a, const Task& b)
        {
            // Сравнение сроков, чтобы первым шёл ближайший.
            return deadline_key(a.get_deadline()) < deadline_key(b.get_deadline());
        });

    while (result.size() > limit) // Проверка, осталось ли больше задач, чем запросили.
    {
        result.pop_back();
    }

    return result;
}

bool add_task(std::vector<Task>& tasks, int& next_id, const std::string& title,
              const std::string& description, const std::string& created_date,
              const std::string& scheduled_date)
{
    if (next_id < 1 || next_id == std::numeric_limits<int>::max()) // Проверка, что счётчик можно увеличить.
    {
        return false;
    }

    if (!is_valid_title(title) || !is_valid_text(description) ||
        !is_valid_creation_date(created_date) ||
        !is_valid_creation_date(scheduled_date)) // Проверка полей новой задачи.
    {
        return false;
    }

    tasks.emplace_back(title, description, next_id, created_date, scheduled_date);
    ++next_id;
    return true;
}

bool remove_task(std::vector<Task>& tasks, int id)
{
    if (id <= 0) // Проверка, что передан назначенный ID.
    {
        return false;
    }

    for (auto it = tasks.begin(); it != tasks.end(); ++it) // Поиск до конца списка задач.
    {
        if (it->get_id() == id) // Проверка совпадения ID.
        {
            tasks.erase(it);
            return true;
        }
    }
    return false;
}

std::vector<Task> tasks_created_on(const std::vector<Task>& tasks, const std::string& date)
{
    std::vector<Task> result;
    for (const Task& task : tasks) // Просматриваем все задачи за один проход.
    {
        if (task.get_created_date() == date) // Проверка совпадения даты создания с выбранным днём.
        {
            result.push_back(task);
        }
    }
    return result;
}
