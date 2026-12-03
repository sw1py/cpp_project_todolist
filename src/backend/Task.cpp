#include "Task.h"

#include <limits>
#include <algorithm>

Task::Task(const std::string& task_name, const std::string& task_description,
           int task_id, const std::string& creation_date)
    : Note(task_name, task_description, task_id, creation_date)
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

void Task::set_deadline(const std::string& date, const std::string& time)
{
    if (date.empty())
    {
        deadline = {};
        return;
    }
    deadline = Deadline{date, time};
}

const Deadline& Task::get_deadline() const
{
    return deadline;
}

Task* find_task_by_id(std::vector<Task>& tasks, int id)
{
    if (id <= 0)
    {
        return nullptr;
    }

    for (Task& task : tasks)
    {
        if (task.get_id() == id)
        {
            return &task;
        }
    }

    return nullptr;
}

std::vector<Task> upcoming_tasks(const std::vector<Task>& tasks,
                                 unsigned int limit, const Deadline& now)
{
    // 05.12.2026 09:00 превращаются в "2026120509:00".
    auto key = [](const Deadline& deadline)
    {
        return deadline.date.substr(6, 4) +  // год
               deadline.date.substr(3, 2) +  // месяц
               deadline.date.substr(0, 2) +  // день
               deadline.time;
    };

    std::vector<Task> result;

    if (now.date.size() != 10 || now.time.size() != 5)
    {
        return result;
    }

    const std::string now_key = key(now);

    for (const Task& task : tasks)
    {
        const Deadline& deadline = task.get_deadline();

        if (!task.is_done() && task.get_id() > 0 &&
            deadline.date.size() == 10 && deadline.time.size() == 5 &&
            key(deadline) >= now_key)
        {
            result.push_back(task);
        }
    }

    std::stable_sort(result.begin(), result.end(),
        [&key](const Task& a, const Task& b)
        {
            return key(a.get_deadline()) < key(b.get_deadline());
        });

    while (result.size() > limit)
    {
        result.pop_back();
    }

    return result;
}

bool add_task(std::vector<Task>& tasks, int& next_id, const std::string& title,
              const std::string& description, const std::string& created_date)
{
    if (next_id < 1 || next_id == std::numeric_limits<int>::max())
    {
        return false;
    }

    tasks.emplace_back(title, description, next_id, created_date);
    ++next_id;
    return true;
}

bool remove_task(std::vector<Task>& tasks, int id)
{
    if (id <= 0)
    {
        return false;
    }

    for (auto it = tasks.begin(); it != tasks.end(); ++it)
    {
        if (it->get_id() == id)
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
    for (const Task& task : tasks)
    {
        if (task.get_created_date() == date)
        {
            result.push_back(task);
        }
    }
    return result;
}
