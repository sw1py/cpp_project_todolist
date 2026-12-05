#ifndef TASK_H
#define TASK_H

#include <string>
#include <vector>
#include "Note.h"
#include "deadlines.h"

class Task : public Note
{
public:
    Task(const std::string& task_name, const std::string& task_description,
         int task_id = 0, const std::string& creation_date = "", const std::string& scheduled_date = "");

    bool is_done() const;

    void mark_done();

    void mark_undone();

    // Пустые дата и время снимают срок. Если новый срок неверный, оставляем старый.
    bool set_deadline(const std::string& date, const std::string& time);
    void remove_deadline();

    const Deadline& get_deadline() const;

private:
    bool done = false;
    Deadline deadline;
};

Task* find_task_by_id(std::vector<Task>& tasks, int id);

std::vector<Task> upcoming_tasks(const std::vector<Task>& tasks,
                                 unsigned int limit, const Deadline& now);

bool add_task(std::vector<Task>& tasks, int& next_id, const std::string& title,
              const std::string& description, const std::string& created_date,
              const std::string& scheduled_date = "");

bool remove_task(std::vector<Task>& tasks, int id);

#endif
