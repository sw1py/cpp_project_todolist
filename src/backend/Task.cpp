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
    if (!done) mark_done(current_moment());
}

bool Task::mark_done(const Deadline& when)
{
    if (!is_valid_deadline(when)) return false;
    completed = when;
    done = true;
    return true;
}

const Deadline& Task::get_completed() const { return completed; }
bool Task::is_important() const { return important; }
void Task::set_important(bool value) { important = value; }

void Task::mark_undone()
{
    done = false;
    completed = {};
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

std::vector<Task> upcoming_tasks(const std::vector<Task>& tasks,
                                 unsigned int limit, const Deadline& now, bool only_important)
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

        if (!task.is_done() && (!only_important || task.is_important()) && task.get_id() > 0 &&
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
              const std::string& description, const std::string& created_date)
{
    if (next_id < 1 || next_id == std::numeric_limits<int>::max()) // Проверка, что счётчик можно увеличить.
    {
        return false;
    }

    if (!is_valid_title(title) || !is_valid_text(description) ||
        !is_valid_creation_date(created_date)) // Проверка полей новой задачи.
    {
        return false;
    }

    tasks.emplace_back(title, description, next_id, created_date);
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

bool is_overdue(const Task& task, const Deadline& now)
{
    return !task.is_done() && is_valid_deadline(now) &&
           is_valid_deadline(task.get_deadline()) &&
           deadline_key(task.get_deadline()) < deadline_key(now);
}

int count_done(const std::vector<Task>& tasks)
{
    int count = 0;
    for (const Task& task : tasks)
    {
        if (task.is_done())
            ++count;
    }
    return count;
}

int count_overdue(const std::vector<Task>& tasks, const Deadline& now)
{
    int count = 0;
    for (const Task& task : tasks)
    {
        if (is_overdue(task, now))
            ++count;
    }
    return count;
}

double TaskStats::missed_percent() const
{
    int count = done_on_time + done_late + overdue_open;
    return count == 0 ? 0 : 100.0 * (done_late + overdue_open) / count;
}

bool TaskStats::has_data() const
{
    return done_on_time + done_late + overdue_open > 0;
}

TaskStats compute_task_stats(const std::vector<Task>& tasks, const Deadline& now,
                             const std::string& category, const std::string& from_date,
                             const std::string& to_date)
{
    TaskStats stats;
    new_Date from, to;
    if ((!from_date.empty() && !date_from_string(from_date, from)) ||
        (!to_date.empty() && !date_from_string(to_date, to)) ||
        (!from_date.empty() && !to_date.empty() && to < from) ||
        !is_valid_deadline(now)) return stats;
    for (const Task& task : tasks)
    {
        if (!category.empty() && task.get_category() != category) continue;
        const Deadline& deadline = task.get_deadline();
        new_Date date;
        bool has_deadline = is_valid_deadline(deadline);
        if (!from_date.empty() || !to_date.empty())
        {
            if (!has_deadline || !date_from_string(deadline.date, date)) continue;
            if ((!from_date.empty() && date < from) || (!to_date.empty() && to < date)) continue;
        }
        ++stats.total;
        if (!has_deadline) ++stats.no_deadline;
        if (task.is_done())
        {
            ++stats.done;
            if (!has_deadline) ++stats.done_no_deadline;
            else if (is_valid_deadline(task.get_completed()))
            {
                if (deadline_key(task.get_completed()) <= deadline_key(deadline)) ++stats.done_on_time;
                else ++stats.done_late;
            }
        }
        else if (has_deadline)
        {
            if (is_overdue(task, now)) ++stats.overdue_open;
            else ++stats.pending;
        }
    }
    return stats;
}

std::map<std::string, TaskStats> stats_by_category(const std::vector<Task>& tasks, const Deadline& now)
{
    std::map<std::string, std::vector<Task>> groups;
    for (const Task& task : tasks) groups[task.get_category()].push_back(task);
    std::map<std::string, TaskStats> result;
    for (const auto& group : groups) result[group.first] = compute_task_stats(group.second, now);
    return result;
}
