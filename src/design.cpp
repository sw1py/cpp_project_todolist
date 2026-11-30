#include "design.h"

void set_line_style(Graph_lib::Line& line, int count_of_pixel, Graph_lib::Line_style::Line_style_type any)
{
    line.set_style(Graph_lib::Line_style(any, count_of_pixel));
}




