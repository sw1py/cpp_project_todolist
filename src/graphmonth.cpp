#include "graphmonth.h"

GraphMonth::GraphMonth(MonthFormat form):
our_form(form) 
{   

    for (int row = 0; row < Utils::count_rows; ++row)
    {   
        Graph_lib::Point h_shift {0, row * CalStyle::day_h};
        Graph_lib::Point w_shift {0, 0};
        if (row == 0)
        {   
            for (int column = form.first_week_day; column < Utils::days_in_week; ++column)
            {
                w_shift = {column * CalStyle::day_w, 0};
                const std::string our_str {std::to_string(column - form.first_week_day + 1)};
                const int day_number {column - form.first_week_day + 1};
                Day* our_day
                {   
                    new Day {CalStyle::lt_first_day + w_shift + h_shift,
                             CalStyle::day_w, CalStyle::day_h, our_str, Day::day_callback, day_number}
                };
        
                GraphMonth::days.push_back(our_day);
            }
        }
        else
        {
            for (int column = 0; column < Utils::days_in_week; ++column)
            {   
                w_shift = {column * CalStyle::day_w, 0};
                const std::string our_str {std::to_string(column + row * Utils::days_in_week - form.first_week_day + 1)};
                const int day_number {column + row * Utils::days_in_week - form.first_week_day + 1};
                Day* our_day
                {   
                new Day {CalStyle::lt_first_day + w_shift + h_shift,
                         CalStyle::day_w, CalStyle::day_h, our_str, Day::day_callback, day_number}
                };
        
                GraphMonth::days.push_back(our_day);
            }
        }
    }
}

MonthFormat GraphMonth::get_month_format()
{
    return our_form;
}

void GraphMonth::set_month_format(MonthFormat form)
{
    our_form = form;
}