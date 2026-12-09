#ifndef TODOLIST_STORAGE_H
#define TODOLIST_STORAGE_H

#include "Note.h"
#include "Task.h"

#include <string>
#include <vector>

struct AppData
{
    std::vector<Note> notes;
    std::vector<Task> tasks;
    std::vector<std::string> custom_categories;
    int next_id = 1; // Общий счётчик для заметок и задач.

    std::vector<std::string> all_categories() const;
    bool add_category(const std::string& name);
    bool rename_category(const std::string& old_name, const std::string& new_name);
    bool remove_category(const std::string& name);
    bool set_record_category(int id, const std::string& category);

    bool save(const std::string& filename) const;

    // Заменяет списки и счётчик только после успешного чтения файла.
    bool load(const std::string& filename);
};

#endif
