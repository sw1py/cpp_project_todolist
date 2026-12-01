#ifndef NOTE_H
#define NOTE_H

#include <string>
#include <vector>

class Note
{
public:
    // Эвелина должна заменить заглушку на реальную дату
    Note(const std::string& note_name, const std::string& note_description,
         int note_id = 0, const std::string& creation_date = "");

    virtual ~Note() = default;

    int get_id() const;

    std::string get_title() const;

    std::string get_description() const;

    std::string get_created_date() const;

    void set_title(const std::string& new_title);

    void set_description(const std::string& new_description);

private:
    int id;
    std::string title;
    std::string description;
    std::string created_date;
};

bool add_note(std::vector<Note>& notes, int& next_id, const std::string& title,
              const std::string& description, const std::string& created_date);

bool remove_note(std::vector<Note>& notes, int id);

// Возвращает копии заметок для отображения.
std::vector<Note> notes_created_on(const std::vector<Note>& notes, const std::string& date);

#endif
