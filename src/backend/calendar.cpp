#include "calendar.h"

Calendar::Calendar()
{
    go_today();
}

void Calendar::next_month()
{
    const new_Date next = add_months(new_Date{year_, month_, 1}, 1);
    go_to(next.year, next.month);
}

void Calendar::prev_month()
{
    const new_Date previous = add_months(new_Date{year_, month_, 1}, -1);
    go_to(previous.year, previous.month);
}

bool Calendar::go_to(int year, int month)
{
    if (days_in_month(year, month) == 0) // Проверка, что указанные месяц и год существуют.
    {
        return false;
    }

    year_ = year;
    month_ = month;
    return true;
}

void Calendar::go_today()
{
    const new_Date current = today();
    if (select(current)) // Проверка, что календарь смог выбрать системную дату.
    {
        go_to(current.year, current.month);
    }
}

bool Calendar::select(const new_Date &d)
{
    if (!is_valid(d)) // Проверка, что выбранный день существует в календаре.
    {
        return false;
    }

    selected_ = d;
    return true;
}
