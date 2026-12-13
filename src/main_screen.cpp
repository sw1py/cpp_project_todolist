#include "main_screen.h"
#include <filesystem>
#include <stdexcept>
#include <utility>


MainScreen::MainScreen(Graph_lib::Window& window)
    : window_ref(window), our_month_graph(calendar.selected()),
      prev_month_button {CalStyle::prev_month_position, "<", -1, *this},
      next_month_button {CalStyle::next_month_position, ">", 1, *this},
      list_screen {window, this, data}
    , record_menu {window, *this, data}
    , overdue_screen {window, *this, data}
    , stats_screen {window, *this, data}
    , overdue_button {{RPStyle::x, RPStyle::overdue_y}, RPStyle::button_w, RPStyle::button_h,
                      "Просроченные", overdue_clicked}
    , stats_button {{RPStyle::x, RPStyle::stats_y}, RPStyle::button_w, RPStyle::button_h,
                    "Статистика", stats_clicked}
    , important_only {{RPStyle::x, RPStyle::important_y}, RPStyle::button_w, RPStyle::button_h,
                      "Только важные", important_clicked}
    , deadlines_title {RPStyle::deadlines_title, "Ближайшие сроки:"}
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

    window_ref.attach(overdue_button);
    window_ref.attach(stats_button);
    window_ref.attach(important_only);
    overdue_button.set_callback_data(this);
    stats_button.set_callback_data(this);
    important_only.set_callback_data(this);
    overdue_button.hide();
    stats_button.hide();
    important_only.hide();
    deadlines_title.set_font_size(12);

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
    }

    our_month_graph.month_name_graph.set_font_size(20);
 };

void MainScreen::set_date(const new_Date& date)
{
    if (calendar.select(date))
        calendar.go_to(date.year, date.month);
}

const new_Date& MainScreen::get_date()
{
    return calendar.selected();
}

ListScreen& MainScreen::get_list_screen_ref()
{
    return list_screen;
}

bool MainScreen::save_records(AppData& changed)
{
    if (!changed.save(data_filename))
        return false;

    data = std::move(changed);
    return true;
}

void MainScreen::build_widgets()
{
    for (auto& db : deadline_buttons)
    {
        window_ref.detach(*db);
        db->schedule_deletion();
    }
    deadline_buttons.clear();

    // Ближайшие невыполненные дедлайны, не больше пяти. Кнопок столько же, сколько дедлайнов.
    const std::vector<Task> upcoming = upcoming_tasks(data.tasks, 5, current_moment(),
                                                      important_only.is_checked());

    for (std::size_t i = 0; i < upcoming.size(); ++i)
    {
        Graph_lib::Point shift {0, static_cast<int>(i) * MSStyle::h_deadline};
        // На кнопке дата без года и время, например «14.12 18:00».
        const Deadline& deadline = upcoming[i].get_deadline();
        const std::string label = deadline.date.substr(0, 5) + " " + deadline.time;
        auto db = std::make_unique<DeadlButton>(
            MSStyle::first_design_point + shift,
            MSStyle::w_deadline, MSStyle::h_deadline,
            label, upcoming[i].get_id(), this);

        deadline_buttons.push_back(std::move(db));
    }
}

void MainScreen::rebuildDays()
{
    for (auto& day : days)
    {
        day->detach_icons(window_ref);
        window_ref.detach(*day);
        day->schedule_deletion();
    }
    days.clear();

    our_month_graph.set_date(calendar.selected());
    const Deadline now = current_moment();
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
                std::to_string(day_number), day_number, this);

            // Сколько задач и заметок создано в этот день
            const std::string date = date_to_string({calendar.selected().year, calendar.selected().month, day_number});
            const std::vector<Task> day_tasks = tasks_created_on(data.tasks, date);
            day->set_counts(static_cast<int>(day_tasks.size()),
                            static_cast<int>(notes_created_on(data.notes, date).size()),
                            count_done(day_tasks), count_overdue(day_tasks, now));

            days.push_back(std::move(day));
            window_ref.attach(*days.back());
            days.back()->attach_icons(window_ref);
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
    overdue_button.show();
    stats_button.show();
    important_only.show();
    window_ref.attach(deadlines_title);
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
    {
        d->detach_icons(window_ref);
        window_ref.detach(*d);
    }

    overdue_button.hide();
    stats_button.hide();
    important_only.hide();
    window_ref.detach(deadlines_title);
}

void MainScreen::refresh()
{
    detach_from();
    attach_to();
}

void MainScreen::open_record_menu(int id, bool is_task, Screen* from)
{
    if (record_menu.prepare(id, is_task, from))
    {
        from->detach_from();
        record_menu.attach_to();
    }
}

const char* MainScreen::get_data_filename() const
{
    return data_filename;
}

void MainScreen::overdue_clicked(Graph_lib::Address, Graph_lib::Address owner)
{
    auto& screen = Graph_lib::reference_to<MainScreen>(owner);
    screen.detach_from();
    screen.overdue_screen.attach_to();
}

void MainScreen::stats_clicked(Graph_lib::Address, Graph_lib::Address owner)
{
    auto& screen = Graph_lib::reference_to<MainScreen>(owner);
    screen.detach_from();
    screen.stats_screen.attach_to();
}

void MainScreen::important_clicked(Graph_lib::Address, Graph_lib::Address owner)
{
    // Флажок «Только важные» поменялся — перестраиваем кнопки дедлайнов.
    Graph_lib::reference_to<MainScreen>(owner).refresh();
}
