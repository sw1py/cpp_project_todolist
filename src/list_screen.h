#ifndef LIST_SCREEN
#define LIST_SCREEN
#include "screen.h"
#include "backend/date.h"
#include "backend/storage.h"
#include "Graph_lib/Graph.h"
#include "back_button.h"
#include "task_screen.h"

class MainScreen;

class ListScreen : public Screen
{
public:
    ListScreen(Graph_lib::Window& window, MainScreen* main_scr_pd, AppData& data);

    void set_date(const new_Date& date);

    void attach_to() override;
    
    void detach_from() override;
    
    void refresh() override;

    // Открывает карточку записи. index — номер в data.tasks или data.notes, -1 — новая запись.
    bool open_card(bool is_task, int index);

private:
    static void task_selected(Graph_lib::Address, Graph_lib::Address owner);
    static void note_selected(Graph_lib::Address, Graph_lib::Address owner);
    static void add_task_clicked(Graph_lib::Address, Graph_lib::Address owner);
    static void add_note_clicked(Graph_lib::Address, Graph_lib::Address owner);
   
    Graph_lib::Window& window_ref;
    new_Date ls_date;
    MainScreen* main_scr_pd;
    const AppData& data;
    Graph_lib::Line high_separator;
    Graph_lib::Line column_separator;
    BackButton back_button;
    Graph_lib::Text date_title;
    Graph_lib::Text tasks_title;
    Graph_lib::Text notes_title;
    Graph_lib::List_box task_list;
    Graph_lib::List_box note_list;
    Graph_lib::Button add_task_button;
    Graph_lib::Button add_note_button;
    TaskScreen task_screen;

};


#endif
