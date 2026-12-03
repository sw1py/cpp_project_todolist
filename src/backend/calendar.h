#pragma once

#include "date.h"

class Calendar
{
public:
    Calendar(); // открывается на текущем месяце + сегодняшний день

    // какой сейчас месяц
    int year() const { return year_; }
    int month() const { return month_; }

    // кнопки "<", ">" и "Сегодня"
    void next_month();
    void prev_month();
    bool go_to(int year, int month); // false для неверного года или месяца.
    void go_today();

    // выбор дня и его возвращение
    bool select(const new_Date &d); // false для неверной даты.
    const new_Date &selected() const { return selected_; }

private:
    int year_ = 1970;
    int month_ = 1;
    new_Date selected_;
};
