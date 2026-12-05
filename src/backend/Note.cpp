#include "Note.h"
#include "date.h"

#include <limits>

Note::Note(const std::string& note_name, const std::string& note_description,
           int note_id, const std::string& creation_date, const std::string& scheduled_date)
    : id(note_id), title(note_name), description(note_description), created_date(creation_date),
      scheduled_date(scheduled_date)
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

std::string Note::get_scheduled_date() const
{
    return scheduled_date;
}

bool Note::set_title(const std::string& new_title)
{
    if (!is_valid_title(new_title))
    {
        return false;
    }

    title = new_title;
    return true;
}

bool Note::set_description(const std::string& new_description)
{
    if (!is_valid_text(new_description))
    {
        return false;
    }

    description = new_description;
    return true;
}

bool is_valid_text(const std::string& text)
{
    // Виджеты обрежут строку на первом нулевом байте.
    return text.find('\0') == std::string::npos;
}

bool is_valid_title(const std::string& title)
{
    return title.find_first_not_of(" \t\r\n\v\f") != std::string::npos && is_valid_text(title);
}

bool is_valid_creation_date(const std::string& date)
{
    new_Date parsed;
    // В старых записях даты могут быть пустыми.
    return date.empty() || date_from_string(date, parsed);
}

bool add_note(std::vector<Note>& notes, int& next_id, const std::string& title,
              const std::string& description, const std::string& created_date,
              const std::string& scheduled_date)
{
    if (next_id < 1 || next_id == std::numeric_limits<int>::max())
    {
        return false;
    }

    if (!is_valid_title(title) || !is_valid_text(description) ||
        !is_valid_creation_date(created_date) ||
        !is_valid_creation_date(scheduled_date))
    {
        return false;
    }

    notes.emplace_back(title, description, next_id, created_date, scheduled_date);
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
