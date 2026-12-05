#include "main_screen.h"
#include "data_file_lock.h"
#include <cstdlib>
#include <filesystem>
#include <iostream>

namespace
{
    std::filesystem::path data_file()
    {
#ifdef _WIN32
        if (const char* app_data = std::getenv("LOCALAPPDATA"))
        {
            return std::filesystem::path(app_data) / "ToDoList" / "todolist.json";
        }
#else
        if (const char* home = std::getenv("HOME"))
        {
#ifdef __APPLE__
            return std::filesystem::path(home) / "Library" / "Application Support" / "ToDoList" / "todolist.json";
#else
            return std::filesystem::path(home) / ".local" / "share" / "ToDoList" / "todolist.json";
#endif
        }
#endif
        return std::filesystem::current_path() / "todolist.json";
    }
}

int main()
try
{
    const std::filesystem::path filename = data_file();
    const DataFileLock lock{filename};

    Graph_lib::Window window{Style::screen_place, w_size, h_size, Style::program_name};
    Graph_lib::prepare_fixed_window(window);

    MainScreen screen{window, filename.string()};
    Graph_lib::show_window(window);
    return Graph_lib::gui_main();
}
catch (const std::exception& error)
{
    std::cerr << error.what() << '\n';
    Graph_lib::show_alert(error.what());
    return 1;
}
