#include "day.h"
#include "list_screen.h"
#include "main_screen.h"
#include <iostream> //потом удалить

Day::Day(Graph_lib::Point xy,const int w,const int h, const std::string& s, Graph_lib::Callback cb,
const int day_number, MainScreen* owner):
Graph_lib::Button(xy, w, h, s, cb), day_number(day_number),
owner(owner)  
{}

void Day::day_callback(Graph_lib::Address pw, Graph_lib::Address ptr)
{
    Graph_lib::reference_to<Day>(ptr).on_click_day();
}

void Day::on_click_day()
{
    new_Date selected = owner->get_date();
    selected.day = day_number;
    owner->set_date(selected);
    ListScreen& list = owner->get_list_screen_ref();
    list.set_date(selected);
    owner->detach_from();
    list.attach_to();
}
