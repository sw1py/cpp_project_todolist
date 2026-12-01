#include "Note.h"

#include <limits>

Note::Note(const std::string& note_name, const std::string& note_description,
           int note_id, const std::string& creation_date)
    : id(note_id), title(note_name), description(note_description), created_date(creation_date)
{
}

int Note::get_id() const
{
    return id;
}

std::string Note::get_title() const
{
    return title;
}

std::string Note::get_description() const
{
    return description;
}

std::string Note::get_created_date() const
{
    return created_date;
}

void Note::set_title(const std::string& new_title)
{
    title = new_title;
}

void Note::set_description(const std::string& new_description)
{
    description = new_description;
}

bool add_note(std::vector<Note>& notes, int& next_id, const std::string& title,
              const std::string& description, const std::string& created_date)
{
    if (next_id < 1 || next_id == std::numeric_limits<int>::max()) // Инклюднул либу только ради того чтобы не делать магических констант
    {
        return false;
    }

    notes.emplace_back(title, description, next_id, created_date);
    ++next_id;
    return true;
}

bool remove_note(std::vector<Note>& notes, int id)
{
    if (id <= 0)
    {
        return false;
    }

    for (auto it = notes.begin(); it != notes.end(); ++it)
    {
        if (it->get_id() == id)
        {
            notes.erase(it);
            return true;
        }
    }
    return false;
}

// Получить заметки сделанные в какой-то день
std::vector<Note> notes_created_on(const std::vector<Note>& notes, const std::string& date)
{
    std::vector<Note> result;
    for (const Note& note : notes)
    {
        if (note.get_created_date() == date)
        {
            result.push_back(note);
        }
    }
    return result;
}
