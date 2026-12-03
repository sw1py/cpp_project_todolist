#include <iostream>
#include <list>
#include <sstream>
#include <cmath>
#include <vector>
#include "Graph_lib/Simple_window.h"
#include "Graph_lib/Graph.h"
#include "design.h"
#include "main_screen.h"

using namespace Graph_lib;

int main() 
try
{

Graph_lib::Window main_tab {Style::screen_place, w_size, h_size, Style::program_name};

Graph_lib::Window& main_tab_ref = main_tab;

Graph_lib::Out_box autist {Style::screen_place, 50, 50, ""};

Date local_date {28, 1, "November"};
int count_t {};
int count_r {};

RightPanel panel {5};

MonthFormat gg {};
gg.count_day_month = 31;
gg.first_week_day = 3;

GraphMonth our_month {gg};
GraphMonth& ref_month = our_month;

MainScreen our_main_scr {main_tab_ref, local_date, count_t, count_r, panel, ref_month};

our_main_scr.attach_to();

main_tab.attach(autist);

main_tab.resizable(nullptr);

gui_main();

return 0;
}
catch (std::exception& e)
{
    std::cerr << e.what() << std::endl;
    return 1;
}
catch(...)
{
    std::cerr << "gavno" << std::endl;
    return 2;
}
