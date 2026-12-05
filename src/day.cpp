#include "day.h"

Day::Day(Graph_lib::Point position, const std::function<void(new_Date)>& on_click)
    : ActionButton(position, Style::day_width - 1, Style::day_height - 1, "",
                   [this, on_click] { on_click(date); })
{
}

void Day::show_date(new_Date new_date, bool in_month, bool is_today, bool has_deadline)
{
    date = new_date;
    set_background(has_deadline ? Style::deadline : Graph_lib::background_color());
    set_text_style(is_today, !in_month);
    set_text(std::to_string(date.day));
}
