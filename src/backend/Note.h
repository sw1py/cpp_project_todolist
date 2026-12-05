#ifndef NOTE_H // Проверка, что заголовок ещё не подключён.
#define NOTE_H

#include <string>
#include <vector>

class Note
{
public:
    // Для новой записи можно передать дату создания через date_to_string(today()).
    Note(const std::string& note_name, const std::string& note_description,
         int note_id = 0, const std::string& creation_date = "", const std::string& scheduled_date = "");

    virtual ~Note() = default;

    int get_id() const;

    std::string get_title() const;

    std::string get_description() const;

    std::string get_created_date() const;

    std::string get_scheduled_date() const;

    bool set_title(const std::string& new_title);

    bool set_description(const std::string& new_description);

private:
    friend struct AppData;

    int id;
    std::string title;
    std::string description;
    std::string created_date;
    std::string scheduled_date;
};

bool is_valid_text(const std::string& text);
bool is_valid_title(const std::string& title);
bool is_valid_creation_date(const std::string& date);

bool add_note(std::vector<Note>& notes, int& next_id, const std::string& title,
              const std::string& description, const std::string& created_date,
              const std::string& scheduled_date = "");

bool remove_note(std::vector<Note>& notes, int id);

// Возвращает копии заметок для отображения.
std::vector<Note> notes_created_on(const std::vector<Note>& notes, const std::string& date);

#endif
