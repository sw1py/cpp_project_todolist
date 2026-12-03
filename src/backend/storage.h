#ifndef TODOLIST_STORAGE_H // Проверка, что заголовок ещё не подключён.
#define TODOLIST_STORAGE_H

#include "Note.h"
#include "Task.h"

#include <string>
#include <vector>

struct AppData
{
    std::vector<Note> notes;
    std::vector<Task> tasks;
    int next_id = 1; // Общий счётчик для заметок и задач.

    bool save(const std::string& filename) const;

    // Заменяет списки и счётчик только после успешного чтения файла.
    bool load(const std::string& filename);
};

#endif
