#include "calendar.h"

MonthTable month_table(int year, int month)
{
    MonthTable table;
    if (month < 1 || month > 12)
        return table;

    Date first{year, month, 1};
    int start_col = weekday(first);                // 1=Пн..7=Вс
    Date first_cell = add_days(first, -start_col); // верхний-левый угол сетки
    Date now = today();

    for (int r = 0; r < 6; ++r)
    {
        for (int c = 0; c < 7; ++c)
        {
            Date d = add_days(first_cell, r * 7 + c);
            Cell &cell = table[r][c];
            cell.date = d;
            cell.in_month = (d.year == year && d.month == month);
            cell.is_today = (d == now);
        }
    }
    return table;
}

Calendar::Calendar()
{
    selected_ = today();
    year_ = selected_.year;
    month_ = selected_.month;
}

void Calendar::next_month()
{
    Date d = add_months(Date{year_, month_, 1}, 1);
    year_ = d.year;
    month_ = d.month;
}

void Calendar::prev_month()
{
    Date d = add_months(Date{year_, month_, 1}, -1);
    year_ = d.year;
    month_ = d.month;
}

void Calendar::go_to(int year, int month)
{
    if (month < 1)
        month = 1;
    if (month > 12)
        month = 12;
    year_ = year;
    month_ = month;
}

void Calendar::go_today()
{
    selected_ = today();
    year_ = selected_.year;
    month_ = selected_.month;
}

void Calendar::select(const Date &d)
{
    selected_ = d;
}
