#include <string>
#include <fstream> // для std::ofstream
#include <iomanip> // для std::quoted
#include <sstream> // для std::istringstream
#include "Task.h"

std::vector<Task> Task::stored_tasks;

Task::Task(std::string task_name, std::string task_description) : Note(task_name, task_description), done(false) { };

bool Task::is_done() const
{ 
    return done; 
};

void Task::mark_done()
{ 
    done = true; 
};

void Task::mark_undone()
{ 
    done = false; 
};

bool Task::save_all(const std::string& filename, const std::vector<Task>& tasks)
{
    std::ofstream tasks_file {filename};
    if (!tasks_file)
    {
        return false;
    }

    for (const Task& task : tasks)
    {
        tasks_file << task.is_done() << ' '
                   << std::quoted(task.get_title()) << ' '
                   << std::quoted(task.get_description()) << '\n';
    }

    tasks_file.close();

    return static_cast<bool>(tasks_file); // true если все гуд
}

bool Task::load_all(const std::string& filename, std::vector<Task>& tasks)
{
    std::ifstream tasks_file {filename};
    if (!tasks_file)
    {
        return false;
    }

    std::vector<Task> loaded_tasks; //временный вектор для чтения

    std::string line;
    while (std::getline(tasks_file, line))
    {
        std::istringstream row(line);
        std::string title;
        std::string description;

        int status = 0;
        if (!(row >> status >> std::quoted(title) >> std::quoted(description))
            || (status != 0 && status != 1))
        {
            return false;
        }

        loaded_tasks.emplace_back(title, description);
        if (status == 1)
        {
            loaded_tasks.back().mark_done();
        }
    }

    if (tasks_file.bad() || !tasks_file.eof())
    {
        return false;
    }

    tasks.swap(loaded_tasks); // для мгновенного обмена содержимым двух векторов без копирования самих элементов, а также для принудительного освобождения оперативной памяти.

    return true;
}

// дедлайн и уведомления добавляет Эвелина
