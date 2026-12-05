#include "graphmonth.h"
#include "utils.h"

namespace
{
    bool has_deadline_on(const std::vector<Task>& tasks, new_Date date)
    {
        const std::string day = date_to_string(date);
        for (const Task& task : tasks)
        {
            if (task.get_deadline().date == day)
            {
                return true;
            }
        }
        return false;
    }
}

void GraphMonth::attach(Graph_lib::Window& window, const std::function<void(new_Date)>& open_day)
{
    constexpr int top = 108;

    for (int column = 0; column < Utils::days_in_week; ++column)
    {
        const int x = Style::margin + column * Style::day_width;
        auto& label = Graph_lib::label(x, top - 28, Style::day_width, 28, weekday_short(column));
        label.center_text();
    }

    for (int row = 0; row < Utils::count_rows; ++row)
    {
        for (int column = 0; column < Utils::days_in_week; ++column)
        {
            auto* day = new Day{{Style::margin + column * Style::day_width,
                                 top + row * Style::day_height}, open_day};
            days.push_back(day);
            day->attach(window);
        }
    }
}

void GraphMonth::refresh(new_Date month, new_Date today, const std::vector<Task>& tasks)
{
    const MonthInfo info = month_info(month.year, month.month);
    const int first_column = info.first_weekday - 1;
    const int last_row = (first_column + info.days - 1) / Utils::days_in_week;
    const new_Date previous = add_months(month, -1);
    const new_Date next = add_months(month, 1);
    const int previous_days = days_in_month(previous.year, previous.month);

    for (int cell = 0; cell < days.size(); ++cell)
    {
        if (cell / Utils::days_in_week > last_row)
        {
            days[cell].hide();
            continue;
        }

        const int day_number = cell - first_column + 1;
        new_Date date{month.year, month.month, day_number};
        // Начало и конец недели могут относиться к соседнему месяцу.
        if (day_number < 1)
            date = {previous.year, previous.month, previous_days + day_number};
        else if (day_number > info.days)
            date = {next.year, next.month, day_number - info.days};

        if (!is_valid(date))
        {
            days[cell].hide();
            continue;
        }

        days[cell].show_date(date, date.month == month.month, date == today, has_deadline_on(tasks, date));
        days[cell].show();
    }
}
