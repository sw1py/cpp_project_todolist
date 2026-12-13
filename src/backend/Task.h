#ifndef TASK_H
#define TASK_H

#include <string>
#include <map>
#include <vector>
#include "Note.h"
#include "deadlines.h"

class Task : public Note
{
public:
    Task(const std::string& task_name, const std::string& task_description,
         int task_id = 0, const std::string& creation_date = "");

    bool is_done() const;

    void mark_done();
    bool mark_done(const Deadline& when);
    const Deadline& get_completed() const;
    bool is_important() const;
    void set_important(bool value);

    void mark_undone();

    // Две пустые строки снимают срок. При ошибке возвращает false и сохраняет старый срок.
    bool set_deadline(const std::string& date, const std::string& time);

    // Очищает дату и время дедлайна.
    void remove_deadline();

    // task.get_deadline().date.empty() вернёт true, если дедлайн не задан.
    const Deadline& get_deadline() const;

private:
    bool done = false;
    Deadline deadline;
    Deadline completed;
    bool important = false;
};

struct TaskStats
{
    int total = 0, done = 0, done_on_time = 0, done_late = 0;
    int done_no_deadline = 0, overdue_open = 0, pending = 0, no_deadline = 0;
    double missed_percent() const;
    // true, если есть задачи со сроком, по которым можно посчитать процент.
    bool has_data() const;
};

bool is_overdue(const Task& task, const Deadline& now);

// Сколько задач из списка выполнено и сколько просрочено (для пиктограмм в календаре).
int count_done(const std::vector<Task>& tasks);
int count_overdue(const std::vector<Task>& tasks, const Deadline& now);
TaskStats compute_task_stats(const std::vector<Task>& tasks, const Deadline& now,
                             const std::string& category = "", const std::string& from_date = "",
                             const std::string& to_date = "");
std::map<std::string, TaskStats> stats_by_category(const std::vector<Task>& tasks, const Deadline& now);

Task* find_task_by_id(std::vector<Task>& tasks, int id);

std::vector<Task> upcoming_tasks(const std::vector<Task>& tasks,
                                 unsigned int limit, const Deadline& now, bool only_important = false);

bool add_task(std::vector<Task>& tasks, int& next_id, const std::string& title,
              const std::string& description, const std::string& created_date);

bool remove_task(std::vector<Task>& tasks, int id);

// Возвращает копии задач для отображения.
std::vector<Task> tasks_created_on(const std::vector<Task>& tasks, const std::string& date);

#endif
