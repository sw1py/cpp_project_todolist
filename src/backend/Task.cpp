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
    if (date.empty() && time.empty())
    {
        remove_deadline();
        return true;
    }

    const Deadline new_deadline{date, time};
    if (!is_valid_deadline(new_deadline))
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

static std::string deadline_key(const Deadline& deadline)
{
    // Ставим год первым, чтобы сравнивать сроки как строки.
    return deadline.date.substr(6, 4) +
           deadline.date.substr(3, 2) +
           deadline.date.substr(0, 2) +
           deadline.time;
}

std::vector<Task> upcoming_tasks(const std::vector<Task>& tasks,
                                 unsigned int limit, const Deadline& now)
{
    std::vector<Task> result;

    if (!is_valid_deadline(now))
    {
        return result;
    }

    const std::string now_key = deadline_key(now);

    for (const Task& task : tasks)
    {
        const Deadline& deadline = task.get_deadline();

        if (!task.is_done() && task.get_id() > 0 &&
            is_valid_deadline(deadline) && deadline_key(deadline) >= now_key)
        {
            result.push_back(task);
        }
    }

    std::stable_sort(result.begin(), result.end(),
        [](const Task& a, const Task& b)
        {
            return deadline_key(a.get_deadline()) < deadline_key(b.get_deadline());
        });

    while (result.size() > limit)
    {
        result.pop_back();
    }

    return result;
}

bool add_task(std::vector<Task>& tasks, int& next_id, const std::string& title,
              const std::string& description, const std::string& created_date,
              const std::string& scheduled_date)
{
    if (next_id < 1 || next_id == std::numeric_limits<int>::max())
    {
        return false;
    }

    if (!is_valid_title(title) || !is_valid_text(description) ||
        !is_valid_creation_date(created_date) ||
        !is_valid_creation_date(scheduled_date))
    {
        return false;
    }

    tasks.emplace_back(title, description, next_id, created_date, scheduled_date);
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
