#include "main_screen.h"
#include "design.h"
#include "Graph_lib/Graph.h"
#include <filesystem>
#include <stdexcept>
#include <utility>
#include "dead_graph.h"
#include "list_screen.h"


MainScreen::MainScreen(Graph_lib::Window& window, int num_t, int num_r)
    : window_ref(window), number_of_tasks(num_t), number_of_records(num_r),
      my_panel(5), our_month_graph(calendar.selected()),
      prev_month_button {CalStyle::prev_month_position, "<", -1, *this},
      next_month_button {CalStyle::next_month_position, ">", 1, *this},
      list_screen {window, this, data}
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
    
    window_ref.attach(prev_month_button);
    window_ref.attach(next_month_button);
    prev_month_button.hide();
    next_month_button.hide();

    for (int col = 0; col < Utils::days_in_week; ++col)
    {
        const Graph_lib::Point position {
            CalStyle::w_lt_first_day + col * CalStyle::day_w + CalStyle::weekday_inset,
            CalStyle::weekday_y
        };
        auto label = std::make_unique<Graph_lib::Text>(position, CalStyle::weekday_names[col]);
        label->set_font(CalStyle::weekday_font);
        label->set_font_size(CalStyle::weekday_font_size);
        weekday_labels.push_back(std::move(label));
    }

    if (std::filesystem::exists(data_filename))
    {
        if (!data.load(data_filename))
            throw std::runtime_error(std::string("Не удалось прочитать ") + data_filename);

        number_of_tasks = static_cast<int>(data.tasks.size());
        number_of_records = static_cast<int>(data.notes.size());
    }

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
    if (calendar.select(date))
        calendar.go_to(date.year, date.month);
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
    return calendar.selected();
}

ListScreen& MainScreen::get_list_screen_ref()
{
    ListScreen& list_screen_ref = list_screen;
    return list_screen_ref;
}

bool MainScreen::save_records(AppData& changed)
{
    if (!changed.save(data_filename))
        return false;

    data = std::move(changed);
    number_of_tasks = static_cast<int>(data.tasks.size());
    number_of_records = static_cast<int>(data.notes.size());
    return true;
}

void MainScreen::change_another_dl_count(int new_dl_count)
{
    my_panel.set_number_deadline(new_dl_count);
    refresh();
}

void MainScreen::build_widgets()
{
    for (auto& db : deadline_buttons)
    {
        window_ref.detach(*db);
        db->schedule_deletion();
    }
    deadline_buttons.clear();

    for (int i = 0; i < my_panel.get_number_deadline(); ++i)
    {
        Graph_lib::Point shift {0, i * MSStyle::h_deadline};
        auto db = std::make_unique<DeadlButton>(
            MSStyle::first_design_point + shift,
            MSStyle::w_deadline, MSStyle::h_deadline,
            "Deadline", i);

        deadline_buttons.push_back(std::move(db));
    }
}

void MainScreen::rebuildDays()
{
    for (auto& day : days)
    {
        window_ref.detach(*day);
        day->schedule_deletion();
    }
    days.clear();

    our_month_graph.set_date(calendar.selected());
    const MonthInfo month = our_month_graph.get_month_format();
    int day_number = 1;

    for (int row = 0; row < Utils::count_rows && day_number <= month.days; ++row)
    {
        const int first_col = row == 0 ? month.first_weekday - 1 : 0;
        for (int col = first_col; col < Utils::days_in_week && day_number <= month.days; ++col)
        {
            const Graph_lib::Point position = CalStyle::lt_first_day +
                Graph_lib::Point{col * CalStyle::day_w, row * CalStyle::day_h};
            auto day = std::make_unique<Day>(position, CalStyle::day_w, CalStyle::day_h,
                std::to_string(day_number), Day::day_callback, day_number, this);
            days.push_back(std::move(day));
            window_ref.attach(*days.back());
            ++day_number;
        }
    }
    window_ref.redraw_all();
}

void MainScreen::change_month(int step)
{
    const int year = calendar.year();
    const int month = calendar.month();
    if (step < 0)
        calendar.prev_month();
    else
        calendar.next_month();

    if (year == calendar.year() && month == calendar.month())
        return;

    calendar.select({calendar.year(), calendar.month(), 1});
    rebuildDays();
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

    for (auto& label : weekday_labels)
        window_ref.attach(*label);

    prev_month_button.show();
    next_month_button.show();
    rebuildDays();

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

    for (auto& label : weekday_labels)
        window_ref.detach(*label);

    prev_month_button.hide();
    next_month_button.hide();

    for (auto& db : deadline_buttons)
        window_ref.detach(*db);

    for (auto& d : days)
        window_ref.detach(*d);
}

void MainScreen::refresh()
{
    detach_from();
    attach_to();
}
