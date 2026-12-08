#ifndef LIST_SCREEN
#define LIST_SCREEN
#include "screen.h"
#include "backend/date.h"
#include "backend/Task.h"
#include "backend/Note.h"
#include "Graph_lib/Graph.h"
#include "back_button.h"

class MainScreen;

class ListScreen : public Screen
{
public:
    ListScreen(Graph_lib::Window& window, MainScreen* main_scr_pd);

    void attach_to();
    
    void detach_from();
    
    void refresh();

    ~ListScreen() noexcept = default;

private:
   
    Graph_lib::Window& window_ref;
    const new_Date ls_date;
    MainScreen* main_scr_pd;
    Graph_lib::Line high_separator;
    BackButton back_button;

};


#endif