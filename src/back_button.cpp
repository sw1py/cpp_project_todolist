#include "back_button.h"

BackButton::BackButton(Graph_lib::Point xy, int w, int h, const std::string& label, Screen* last_scr, Screen* this_scr) :
Button(xy, w, h, label, back_but_callback), last_screen(last_scr), this_screen(this_scr) {}


void BackButton::back_but_callback(Graph_lib::Address, Graph_lib::Address ptr)
{
    Graph_lib::reference_to<BackButton>(ptr).on_click_bb();
}

void BackButton::on_click_bb()
{
    this_screen->detach_from();
    last_screen->attach_to();
}

void BackButton::set_last_screen(Screen* last_scr)
{
    last_screen = last_scr;
}
