#ifndef DATE_H
#define DATE_H

#include <string>

struct new_Date
{
    int year = 1970; // 1..9999
    int month = 1; // 1..12
    int day = 1;   // 1..31
};

bool operator==(const new_Date &a, const new_Date &b);

int days_in_month(int year, int month);
bool is_valid(const new_Date &d);

new_Date today(); // Если часы недоступны, вернёт {0, 0, 0}.

struct MonthInfo
{
    int days = 0;
    int first_weekday = 0; // 1 — понедельник, 7 — воскресенье, 0 — ошибка.
};

MonthInfo month_info(int year, int month);

new_Date add_months(const new_Date &d, int n);

std::string date_to_string(const new_Date &d); // дд.мм.гггг

bool date_from_string(const std::string &s, new_Date &out);

const char *month_name(int month); // 1..12
const char *weekday_short(int wd); // 0..6, "Пн".."Вс"

#endif
