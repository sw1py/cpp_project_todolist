#include "Task.h"

#include <limits>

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
