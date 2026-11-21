#ifndef NOTE_H
#define NOTE_H

#include <string>
#include <vector>

class Note
{
public:
    Note(std::string note_name, std::string note_description);

    virtual ~Note();

    std::string get_title() const;

    std::string get_description() const;

    void set_title(std::string new_title);

    void set_description(std::string new_description);

    static bool save_all(const std::string& filename, const std::vector<Note>& notes);

    static bool load_all(const std::string& filename, std::vector<Note>& notes);

private:
    std::string title;
    std::string description;
    static std::vector<Note> stored_notes;
};

#endif