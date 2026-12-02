#pragma once

#include <string>

struct Date
{
    int year = 1970;
    int month = 1; // 1..12
    int day = 1;   // 1..31
};

bool operator==(const Date &a, const Date &b);
bool operator!=(const Date &a, const Date &b);
bool operator<(const Date &a, const Date &b);

bool is_leap_year(int year);
int days_in_month(int year, int month); // 0, если месяц некорректный
bool is_valid(const Date &d);

Date today();

// День недели: 0 - понедельник,..., 6 - воскресенье
int weekday(const Date &d);

// 1 - понедельник, 2 - вторник, ..., 7 - воскресенье. 0, если месяц некорректный.
int first_weekday(int year, int month);

struct MonthInfo
{
    int year = 1970;
    int month = 1;
    int days = 0;          // сколько в месяце дней (28..31)
    int first_weekday = 0; // с какого дня недели начинается (1..7, 1 - Пн)
};

MonthInfo month_info(int year, int month);

Date add_days(const Date &d, int n); // n > 0 - сдвиг вперед, n < 0 - назад
Date add_months(const Date &d, int n);
int days_between(const Date &a, const Date &b);

std::string date_to_string(const Date &d);
bool date_from_string(const std::string &s, Date &out);

const char *month_name(int month); // 1..12
const char *weekday_short(int wd); // 0..6, "Пн".."Вс"
