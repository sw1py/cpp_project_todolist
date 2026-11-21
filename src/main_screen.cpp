#include "main_screen.h"
#include "design.h"
#include "Graph_lib/Graph.h"
#include "iostream"

MainScreen::MainScreen(Date ld, int num_t, int num_r)
    : local_data(ld), number_of_tasks(num_t), number_of_records(num_r)
    , right_separator {highest_point_right_separator, low_point_right_separator}
    , high_separator  {left_point_high_separator, right_point_high_separator}
    , upper_board {left_point_upper_board, right_point_upper_board}
    , lower_board {left_point_lower_board, right_point_lower_board}
    , left_board {high_point_left_board, low_point_left_board}
    , right_board {high_point_right_board, low_point_right_board}
 {
    set_line_style(high_separator, separator_pixel_count, Graph_lib::Line_style::solid);
    set_line_style(right_separator, separator_pixel_count, Graph_lib::Line_style::solid);
    set_line_style(upper_board, separator_pixel_count, Graph_lib::Line_style::solid);
    set_line_style(lower_board, separator_pixel_count, Graph_lib::Line_style::solid);
    set_line_style(left_board, separator_pixel_count, Graph_lib::Line_style::solid);
    set_line_style(right_board, separator_pixel_count, Graph_lib::Line_style::solid);
 };

void MainScreen::set_number_of_tasks(int new_number_of_tasks)
{
    number_of_tasks = new_number_of_tasks;
}

void MainScreen::set_number_records(int new_number_records)
{
    number_of_records = new_number_records;
}

int MainScreen::get_number_of_tasks()
{
    return number_of_tasks;
}

int MainScreen::get_number_of_records()
{
    return number_of_records;
}

Date MainScreen::get_date()
{
    return local_data;
}

void MainScreen::attach_to(Graph_lib::Window& win)
{
    win.attach(MainScreen::right_board);
    win.attach(MainScreen::left_board);
    win.attach(MainScreen::upper_board);
    win.attach(MainScreen::lower_board);
    win.attach(MainScreen::right_separator);
    win.attach(MainScreen::high_separator);
}

void MainScreen::detach_from(Graph_lib::Window& win)
{
    win.detach(MainScreen::right_board);
    win.detach(MainScreen::left_board);
    win.detach(MainScreen::upper_board);
    win.detach(MainScreen::lower_board);
    win.detach(MainScreen::right_separator);
    win.detach(MainScreen::high_separator);
}

void MainScreen::refresh()
{
std::cout << "gavno";
}