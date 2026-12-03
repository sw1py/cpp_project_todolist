#ifndef TASK_H
#define TASK_H

#include <string>
#include <vector>
#include "Note.h"

struct Deadline
{
    std::string date;
    std::string time;
};

class Task : public Note
{
public:
    Task(const std::string& task_name, const std::string& task_description,
         int task_id = 0, const std::string& creation_date = "");

    bool is_done() const;

    void mark_done();

    void mark_undone();

    // Пустая дата убирает дедлайн полностью. Если передать в date пустую строку "", то метод очистит оба поля дедлайна
    void set_deadline(const std::string& date, const std::string& time);

    // task.get_deadline().date.empty() вернёт true, если дедлайн не задан.
    const Deadline& get_deadline() const;

private:
    bool done = false;
    Deadline deadline;
};

Task* find_task_by_id(std::vector<Task>& tasks, int id);

std::vector<Task> upcoming_tasks(const std::vector<Task>& tasks,
                                 unsigned int limit, const Deadline& now);

bool add_task(std::vector<Task>& tasks, int& next_id, const std::string& title,
              const std::string& description, const std::string& created_date);

bool remove_task(std::vector<Task>& tasks, int id);

// Возвращает копии задач для отображения.
std::vector<Task> tasks_created_on(const std::vector<Task>& tasks, const std::string& date);

#endif
