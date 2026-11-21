#ifndef TASK_H
#define TASK_H

#include <string>
#include <vector>
#include "Note.h"

class Task : public Note
{
public:
    Task(std::string task_name, std::string task_description);

    bool is_done() const;

    void mark_done();

    void mark_undone();

    static bool save_all(const std::string& filename, const std::vector<Task>& tasks);

    static bool load_all(const std::string& filename, std::vector<Task>& tasks);

    // дедлайн и уведомления добавляет Эвелина

private:
    bool done;
    static std::vector<Task> stored_tasks;
};

#endif