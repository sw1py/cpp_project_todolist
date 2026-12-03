#include "main_screen.h"
#include "design.h"
#include "Graph_lib/Graph.h"
#include <iostream>


MainScreen::MainScreen(Date ld, int num_t, int num_r)
    : local_date(ld), number_of_tasks(num_t), number_of_records(num_r)
    , right_separator {MSStyle::highest_point_right_separator, MSStyle::low_point_right_separator}
    , high_separator  {MSStyle::left_point_high_separator, MSStyle::right_point_high_separator}
    , low_separator {MSStyle::left_point_low_separator, MSStyle::right_point_low_separator}
    , upper_board {Style::left_point_upper_board, Style::right_point_upper_board}
    , lower_board {Style::left_point_lower_board, Style::right_point_lower_board}
    , left_board {Style::high_point_left_board, Style::low_point_left_board}
    , right_board {Style::high_point_right_board, Style::low_point_right_board}
 {
    set_line_style(high_separator, Style::separator_pixel_count, Graph_lib::Line_style::solid);
    set_line_style(right_separator, Style::separator_pixel_count, Graph_lib::Line_style::solid);
    set_line_style(low_separator, Style::separator_pixel_count, Graph_lib::Line_style::solid);
    set_line_style(upper_board, Style::border_pixel_count, Graph_lib::Line_style::solid);
    set_line_style(lower_board, Style::border_pixel_count, Graph_lib::Line_style::solid);
    set_line_style(left_board, Style::border_pixel_count, Graph_lib::Line_style::solid);
    set_line_style(right_board, Style::border_pixel_count, Graph_lib::Line_style::solid);
 };

void MainScreen::set_number_of_tasks(int new_number_of_tasks)
{
    number_of_tasks = new_number_of_tasks;
}

void MainScreen::set_number_records(int new_number_records)
{
    number_of_records = new_number_records;
}

void MainScreen::set_date(const Date& date)
{
    local_date = date;
}

int MainScreen::get_number_of_tasks()
{
    return number_of_tasks;
}

int MainScreen::get_number_of_records()
{
    return number_of_records;
}

const Date& MainScreen::get_date()
{
    return local_date;
}

void MainScreen::attach_to(Graph_lib::Window& win)
{
    win.attach(MainScreen::right_board);
    win.attach(MainScreen::left_board);
    win.attach(MainScreen::upper_board);
    win.attach(MainScreen::lower_board);
    win.attach(MainScreen::right_separator);
    win.attach(MainScreen::high_separator);
    win.attach(MainScreen::low_separator);
}

void MainScreen::detach_from(Graph_lib::Window& win)
{
    win.detach(MainScreen::right_board);
    win.detach(MainScreen::left_board);
    win.detach(MainScreen::upper_board);
    win.detach(MainScreen::lower_board);
    win.detach(MainScreen::right_separator);
    win.detach(MainScreen::high_separator);
    win.detach(MainScreen::low_separator);
}


void MainScreen::refresh()
{
std::cout << "gavno" << std::endl;
}
