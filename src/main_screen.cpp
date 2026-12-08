#include "main_screen.h"
#include "design.h"
#include "Graph_lib/Graph.h"
#include <iostream>
#include "dead_graph.h"
#include "list_screen.h"


MainScreen::MainScreen(Graph_lib::Window& window, int num_t, int num_r, RightPanel& right_panel_vector)
    : window_ref(window), number_of_tasks(num_t), number_of_records(num_r),
      my_panel(right_panel_vector), our_month_graph(today()), list_screen {window, this} 
    , right_separator {MSStyle::highest_point_right_separator, MSStyle::low_point_right_separator}
    , high_separator  {MSStyle::left_point_high_separator, MSStyle::right_point_high_separator}
    , low_separator {MSStyle::left_point_low_separator, MSStyle::right_point_low_separator}
    , upper_board {Style::left_point_upper_board, Style::right_point_upper_board}
    , lower_board {Style::left_point_lower_board, Style::right_point_lower_board}
    , left_board {Style::high_point_left_board, Style::low_point_left_board}
    , right_board {Style::high_point_right_board, Style::low_point_right_board}
    , calendar_high_sep {CalStyle::left_point_cal_sep, CalStyle::right_point_cal_sep}
 {
    set_line_style(high_separator, Style::separator_pixel_count, Graph_lib::Line_style::solid);
    set_line_style(right_separator, Style::separator_pixel_count, Graph_lib::Line_style::solid);
    set_line_style(low_separator, Style::separator_pixel_count, Graph_lib::Line_style::solid);
    set_line_style(upper_board, Style::border_pixel_count, Graph_lib::Line_style::solid);
    set_line_style(lower_board, Style::border_pixel_count, Graph_lib::Line_style::solid);
    set_line_style(left_board, Style::border_pixel_count, Graph_lib::Line_style::solid);
    set_line_style(right_board, Style::border_pixel_count, Graph_lib::Line_style::solid);
    set_line_style(calendar_high_sep, CalStyle::calendar_table_pixel_count, Graph_lib::Line_style::solid);
    
    local_date = today();

    our_month_graph.month_name_graph.set_font_size(20);
 };

void MainScreen::set_number_of_tasks(int new_number_of_tasks)
{
    number_of_tasks = new_number_of_tasks;
}

void MainScreen::set_number_records(int new_number_records)
{
    number_of_records = new_number_records;
}

void MainScreen::set_date(const new_Date& date)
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

GraphMonth& MainScreen::get_month_graph()
{
    return our_month_graph;
}

const new_Date& MainScreen::get_date()
{
    return local_date;
}

ListScreen& MainScreen::get_list_screen_ref()
{
    ListScreen& list_screen_ref = list_screen;
    return list_screen_ref;
}

void MainScreen::change_another_dl_count(int new_dl_count)
{
    my_panel.set_number_deadline(new_dl_count);
    std::cout << "New deadline count: " << my_panel.get_number_deadline() << std::endl;
    refresh();
}

void MainScreen::build_widgets()
{   
    std::cout << "go to the build\n";
    for (auto& d : days) 
    {
        window_ref.detach(*d);
    }
    std::cout << "detached days\n";
    days.clear();
    std::cout << "deleted days\n";

    for (auto& db : deadline_buttons)
    {   
        std::cout << "detached deadline\n";
        window_ref.detach(*db);
    }
    deadline_buttons.clear();
    std::cout << "cleared deadlines vector\n";
    my_panel.right_panel_vector.clear();

        const MonthInfo& mf = our_month_graph.get_month_format();
        const int day_count = mf.days;
        int day_number = 1;

        for (int row = 0; row < Utils::count_rows && day_number <= day_count; ++row)
        {
            const int col_start = (row == 0) ? mf.first_weekday : 0;
            for (int col = col_start; col < Utils::days_in_week && day_number <= day_count; ++col)
            {

                Graph_lib::Point pos = CalStyle::lt_first_day
                    + Graph_lib::Point{col * CalStyle::day_w, row * CalStyle::day_h};

                auto day = std::make_unique<Day>(
                    pos, CalStyle::day_w, CalStyle::day_h,
                    std::to_string(day_number),
                    Day::day_callback, day_number, this);

                days.push_back(std::move(day));                             
                
                ++day_number;
                std::cout << "created day " << day_number << std::endl;
            }

        }


        for (int i = 0; i < my_panel.get_number_deadline(); ++i)
        {
            Graph_lib::Point shift {0, i * MSStyle::h_deadline};
            auto db = std::make_unique<DeadlButton>(
                MSStyle::first_design_point + shift,
                MSStyle::w_deadline, MSStyle::h_deadline,
                "Deadline", i);

            deadline_buttons.push_back(std::move(db));
            my_panel.right_panel_vector.push_back(*deadline_buttons.back()); 

            std::cout << "created deadline " << i << std::endl;
        }
}

void MainScreen::attach_to()
{   

    MainScreen::build_widgets();

    window_ref.attach(our_month_graph.month_name_graph);

    window_ref.attach(right_board);
    window_ref.attach(left_board);
    window_ref.attach(upper_board);
    window_ref.attach(lower_board);
    window_ref.attach(right_separator);
    window_ref.attach(high_separator);
    window_ref.attach(low_separator);
    window_ref.attach(calendar_high_sep);

    for (auto& db : deadline_buttons)
        window_ref.attach(*db);

    for (auto& d : days)
        window_ref.attach(*d);

}

void MainScreen::detach_from()
{   
    window_ref.detach(our_month_graph.month_name_graph);

    window_ref.detach(right_board);
    window_ref.detach(left_board);
    window_ref.detach(upper_board);
    window_ref.detach(lower_board);
    window_ref.detach(right_separator);
    window_ref.detach(high_separator);
    window_ref.detach(low_separator);
    window_ref.detach(calendar_high_sep);

    for (auto& db : deadline_buttons)
        window_ref.detach(*db);
    my_panel.right_panel_vector.clear();   // только view, не удаляет

    for (auto& d : days)
        window_ref.detach(*d);
}

void MainScreen::refresh()
{
    detach_from();
    attach_to();
}
