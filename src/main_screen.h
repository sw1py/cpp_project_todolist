#ifndef TO_DO_LIST_GRAPH
#define TO_DO_LIST_GRAPH

#include "backend/storage.h"
#include "dead_graph.h"
#include "graphmonth.h"

class MainScreen
{
public:
    MainScreen(Graph_lib::Window& window, const std::string& filename);
    MainScreen(const MainScreen&) = delete;
    MainScreen& operator=(const MainScreen&) = delete;

private:
    bool save_changes(AppData& changed);
    std::string display_date(const Note& note) const;
    std::string display_date(const Task& task) const;
    void add_button(int x, int y, int width, const char* text, std::function<void()> action);
    void build_home();
    void build_day_list();
    Graph_lib::ItemList& build_list(int x, bool task);
    void build_editor();
    void show_screen(Graph_lib::WidgetGroup& screen);
    void show_home();
    void refresh_home();
    void change_month(int step);
    void open_day(new_Date date);
    void refresh_day_list();
    void show_entry_menu(bool task, int id);
    void open_editor(bool task, int id);
    void close_editor();
    void show_editor_error(const char* message, Graph_lib::TextField* input = nullptr);
    void save_entry();

    Graph_lib::Window& window;
    GraphMonth month_grid;
    RightPanel right_panel;
    Graph_lib::Vector_ref<Graph_lib::ActionButton> buttons;
    std::string filename;
    AppData data;

    new_Date current_day;
    new_Date shown_month;
    new_Date selected_day;

    Graph_lib::WidgetGroup* home = nullptr;
    Graph_lib::WidgetGroup* day_list = nullptr;
    Graph_lib::WidgetGroup* editor = nullptr;
    Graph_lib::WidgetGroup* current_screen = nullptr;
    Graph_lib::WidgetGroup* editor_return = nullptr;
    Graph_lib::Label* month_title = nullptr;
    Graph_lib::Label* day_title = nullptr;
    Graph_lib::ItemList* task_list = nullptr;
    Graph_lib::ItemList* note_list = nullptr;
    Graph_lib::Label* editor_title = nullptr;
    Graph_lib::Label* time_label = nullptr;
    Graph_lib::TextField* title_input = nullptr;
    Graph_lib::TextField* time_input = nullptr;
    Graph_lib::TextField* description_input = nullptr;
    Graph_lib::Label* editor_error = nullptr;
    int editing_id = 0;
    bool editing_task = false;
    std::string editing_date;
};

#endif
