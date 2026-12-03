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



Date local_date {28, 1, "November"};
int count_t {};
int count_r {};

MainScreen our_main_scr {local_date, count_t, count_r};

our_main_scr.attach_to(main_tab);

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
