#include <iostream>
#include "design.h"
#include "main_screen.h"

int main() 
try
{

Graph_lib::Window main_tab {Style::screen_place, w_size, h_size, Style::program_name};

MainScreen our_main_scr {main_tab};

our_main_scr.attach_to();

main_tab.resizable(nullptr);

Graph_lib::gui_main();

return 0;

}
catch (std::exception& e)
{
    std::cerr << e.what() << std::endl;
    return 1;
}
catch(...)
{
    std::cerr << "Error!" << std::endl;
    return 2;
}
