#ifndef TASK_SCREEN
#define TASK_SCREEN

#include "screen.h"
#include "back_button.h"
#include "backend/storage.h"

class MainScreen;

class TaskScreen : public Screen
{
public:
    TaskScreen(Graph_lib::Window& window, Screen& list, MainScreen& main_screen, AppData& data);

    bool prepare(const new_Date& date, bool is_task, int index);
    void attach_to() override;
    void detach_from() override;
    void refresh() override;

private:
    static void save_callback(Graph_lib::Address, Graph_lib::Address owner);
    Note* find_entry(AppData& source) const;
    void save();
    void show_error(const std::string& message);

    Graph_lib::Window& window_ref;
    Screen& list_screen;
    MainScreen& main_screen;
    AppData& data;
    new_Date selected_date;
    int entry_index = -1;
    bool editing_task = true;

    Graph_lib::Line high_separator;
    BackButton back_button;
    Graph_lib::Button save_button;
    Graph_lib::Text heading;
    Graph_lib::Text title_label;
    Graph_lib::Text description_label;
    Graph_lib::Text date_label;
    Graph_lib::Text time_label;
    Graph_lib::In_box title_input;
    Graph_lib::In_box description_input;
    Graph_lib::Out_box date_output;
    Graph_lib::In_box time_input;
    Graph_lib::Out_box error_output;
};

#endif
