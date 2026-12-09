#include "Overdue_deadline.h"

#include <algorithm>
#include <utility>

std::vector<Task> get_overdue(const AppData& data)
{
    std::vector<Task> result;
    const Deadline now = current_moment();
    if (!is_valid_deadline(now)) return result;

    for (const Task& task : data.tasks)
    {
        if (task.get_id() > 0 && is_overdue(task, now))
            result.push_back(task);
    }

    std::stable_sort(result.begin(), result.end(),
        [](const Task& first, const Task& second)
        {
            return deadline_key(first.get_deadline()) < deadline_key(second.get_deadline());
        });
    return result;
}

bool complete_overdue(AppData& data, int task_id, const std::string& filename)
{
    if (task_id <= 0 || filename.empty()) return false;

    const Deadline now = current_moment();
    AppData changed = data;
    Task* task = find_task_by_id(changed.tasks, task_id);
    if (!task || !is_overdue(*task, now) || !task->mark_done(now)) return false;

    if (!changed.save(filename)) return false;
    data = std::move(changed);
    return true;
}

bool reschedule_overdue(AppData& data, int task_id, const std::string& new_date,
                        const std::string& new_time, const std::string& filename)
{
    if (task_id <= 0 || filename.empty()) return false;

    const Deadline now = current_moment();
    AppData changed = data;
    Task* task = find_task_by_id(changed.tasks, task_id);
    if (!task || !is_overdue(*task, now) || !task->set_deadline(new_date, new_time))
        return false;

    if (!changed.save(filename)) return false;
    data = std::move(changed);
    return true;
}
