#include "day.h"
#include <iostream> //потом удалить

Day::Day(Graph_lib::Point xy,const int w,const int h, const std::string s, Graph_lib::Callback cb, const int day_number):
Graph_lib::Button(xy, w, h, s, cb), visual_day(xy, w, h), day_number(day_number) 
{}

void Day::day_callback(Graph_lib::Address pw, Graph_lib::Address ptr)
{
    Graph_lib::reference_to<Day>(ptr).on_click_day();
}

void Day::on_click_day()
{
    std::cout << day_number;
}