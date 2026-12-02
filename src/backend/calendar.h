#pragma once

#include <array>
#include <map>
#include <string>
#include <vector>

#include "date.h"

struct Cell
{
    Date date;
    bool in_month = false; // false, значит это день соседнего месяца
    bool is_today = false;
};

using MonthTable = std::array<std::array<Cell, 7>, 6>;

MonthTable month_table(int year, int month);

struct Entry
{
    int id = 0;
    std::string title;
};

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
    void go_to(int year, int month);
    void go_today();

    MonthTable grid() const { return month_table(year_, month_); }

    // выбор дня и его возвращение
    void select(const Date &d);
    const Date &selected() const { return selected_; }

private:
    int year_;
    int month_;
    Date selected_;
    std::map<Date, std::vector<Entry>> entries_;
};
