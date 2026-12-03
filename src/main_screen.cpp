#include "main_screen.h"
#include "design.h"
#include "Graph_lib/Graph.h"
#include <iostream>
#include "dead_graph.h"


MainScreen::MainScreen(Graph_lib::Window& window, Date ld, int num_t, int num_r, RightPanel& right_panel, GraphMonth& our_month)
    : window_ref(window), local_date(ld), number_of_tasks(num_t), number_of_records(num_r), my_panel(right_panel), our_month_graph(our_month) 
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
    refresh();
}

void MainScreen::set_number_records(int new_number_records)
{
    number_of_records = new_number_records;
    refresh();
}

void MainScreen::set_date(const Date& date)
{
    local_date = date;
    refresh();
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

void MainScreen::change_another_dl_count(int new_dl_count)
{
    my_panel.set_number_deadline(new_dl_count);
    refresh();
}

void MainScreen::attach_to()
{
    window_ref.attach(MainScreen::right_board);
    window_ref.attach(MainScreen::left_board);
    window_ref.attach(MainScreen::upper_board);
    window_ref.attach(MainScreen::lower_board);
    window_ref.attach(MainScreen::right_separator);
    window_ref.attach(MainScreen::high_separator);
    window_ref.attach(MainScreen::low_separator);

    for (int i = 0; i < my_panel.get_number_deadline(); ++i)
    {
        window_ref.attach(my_panel.right_panel[i]);
    }

    for (int i = 0; i < our_month_graph.get_month_format().count_day_month; ++i)
    {
        window_ref.attach(our_month_graph.days[i]);
    }
}

void MainScreen::detach_from()
{
    window_ref.detach(MainScreen::right_board);
    window_ref.detach(MainScreen::left_board);
    window_ref.detach(MainScreen::upper_board);
    window_ref.detach(MainScreen::lower_board);
    window_ref.detach(MainScreen::right_separator);
    window_ref.detach(MainScreen::high_separator);
    window_ref.detach(MainScreen::low_separator);

    for (int i = 0; i < my_panel.get_number_deadline(); ++i)
    {
        window_ref.detach(my_panel.right_panel[i]);
    }

    for (int i = 0; i < our_month_graph.get_month_format().count_day_month; ++i)
    {
        window_ref.detach(our_month_graph.days[i]);
    }
}


void MainScreen::refresh()
{
    detach_from();
    attach_to();
    std::cout << "gavno" << std::endl;
}

