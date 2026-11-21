#include <string>
#include <fstream> // для std::ofstream
#include <iomanip> // для std::quoted
#include <sstream> // для std::istringstream
#include "Note.h"

std::vector<Note> Note::stored_notes;

Note::Note(std::string note_name, std::string note_description) : title(note_name), description(note_description) { };

Note::~Note() { };

std::string Note::get_title() const 
{ 
    return title; 
};

std::string Note::get_description() const 
{ 
    return description; 
};

void Note::set_title(std::string new_title)
{
    title = new_title;
}

void Note::set_description(std::string new_description)
{
    description = new_description;
}

bool Note::save_all(const std::string& filename, const std::vector<Note>& notes)
{
    std::ofstream notes_file {filename};
    if (!notes_file)
    {
        return false;
    }

    for (const Note& note : notes)
    {
        notes_file << std::quoted(note.get_title()) << ' '
                   << std::quoted(note.get_description()) << '\n';
    }

    notes_file.close();

    return static_cast<bool>(notes_file); // true если все гуд
}

bool Note::load_all(const std::string& filename, std::vector<Note>& notes)
{
    std::ifstream notes_file {filename};
    if (!notes_file)
    {
        return false;
    }

    std::vector<Note> loaded_notes; //временный вектор для чтения

    std::string line;
    while (std::getline(notes_file, line))
    {
        std::istringstream row(line);
        std::string title;
        std::string description;

        if (!(row >> std::quoted(title) >> std::quoted(description)))
        {
            return false;
        }

        loaded_notes.emplace_back(title, description); //объект создаётся сразу внутри вектора
    }

    if (notes_file.bad() || !notes_file.eof())
    {
        return false;
    }

    notes.swap(loaded_notes); // для мгновенного обмена содержимым двух векторов без копирования самих элементов, а также для принудительного освобождения оперативной памяти.

    return true;
}
