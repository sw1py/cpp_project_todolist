#ifndef BACK_BUTTON
#define BACK_BUTTON

#include "screen.h"
#include "Graph_lib/GUI.h"

class BackButton : public Graph_lib::Button
{
public:
    BackButton(Graph_lib::Point xy, int w, int h, const std::string& label, Graph_lib::Callback cb, Screen* last_scr, Screen* this_scr);

    static void back_but_callback(Graph_lib::Address pw, Graph_lib::Address ptr);
    void on_click_bb();

private:
    Screen* last_screen;
    Screen* this_screen;
};

class SaveButton : public Graph_lib::Button
{
public:
    SaveButton(Graph_lib::Point xy, int w, int h, Graph_lib::Callback cb, Screen* last_scr, Screen* this_scr);

    static void save_button_callback(Graph_lib::Address pw, Graph_lib::Address ptr);
    void sb_on_click();
};

#endif