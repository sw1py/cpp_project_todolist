#ifndef TODOLIST_STORAGE_H
#define TODOLIST_STORAGE_H

#include "Note.h"
#include "Task.h"

#include <string>
#include <vector>

// next_id — общий счётчик для заметок и задач.
bool save_data(const std::string& filename, const std::vector<Note>& notes,
               const std::vector<Task>& tasks, int next_id);

// Данные в памяти заменяются только после успешной загрузки всех записей.
bool load_data(const std::string& filename, std::vector<Note>& notes,
               std::vector<Task>& tasks, int& next_id);

struct AppData
{
    std::vector<Note> notes;
    std::vector<Task> tasks;
    int next_id = 1;

    bool save(const std::string& filename) const
    {
        return save_data(filename, notes, tasks, next_id);
    }

    bool load(const std::string& filename)
    {
        return load_data(filename, notes, tasks, next_id);
    }
};

#endif
