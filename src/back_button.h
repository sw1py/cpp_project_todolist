#ifndef BACK_BUTTON
#define BACK_BUTTON

#include "screen.h"
#include "Graph_lib/GUI.h"

class BackButton : public Graph_lib::Button
{
public:
    BackButton(Graph_lib::Point xy, int w, int h, const std::string& label, Screen* last_scr, Screen* this_scr);

    static void back_but_callback(Graph_lib::Address, Graph_lib::Address ptr);
    void on_click_bb();

    // Меню записи открывается с разных экранов, поэтому экран для возврата можно поменять.
    void set_last_screen(Screen* last_scr);

private:
    Screen* last_screen;
    Screen* this_screen;
};

#endif
