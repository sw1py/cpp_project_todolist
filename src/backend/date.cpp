#include "date.h"

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <ctime>

// счёт дней от эпохи (реализация Howard Hinnant)
static int64_t days_from_civil(int y, int m, int d)
{
    y -= (m <= 2);
    const int64_t era = (y >= 0 ? y : y - 399) / 400;
    const unsigned yoe = static_cast<unsigned>(y - era * 400);
    const unsigned doy = static_cast<unsigned>((153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1);
    const unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + static_cast<int64_t>(doe) - 719468;
}

static Date civil_from_days(int64_t z)
{
    z += 719468;
    const int64_t era = (z >= 0 ? z : z - 146096) / 146097;
    const unsigned doe = static_cast<unsigned>(z - era * 146097);
    const unsigned yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    const int64_t yy = static_cast<int64_t>(yoe) + era * 400;
    const unsigned doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    const unsigned mp = (5 * doy + 2) / 153;

    Date r;
    r.day = static_cast<int>(doy - (153 * mp + 2) / 5 + 1);
    r.month = static_cast<int>(mp < 10 ? mp + 3 : mp - 9);
    r.year = static_cast<int>(yy + (r.month <= 2));
    return r;
}

bool operator==(const Date &a, const Date &b)
{
    return a.year == b.year && a.month == b.month && a.day == b.day;
}
bool operator!=(const Date &a, const Date &b)
{
    return !(a == b);
}
bool operator<(const Date &a, const Date &b)
{
    if (a.year != b.year)
        return a.year < b.year;
    if (a.month != b.month)
        return a.month < b.month;
    return a.day < b.day;
}

bool is_leap_year(int year)
{
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int days_in_month(int year, int month)
{
    static const int d[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month < 1 || month > 12)
        return 0;
    if (month == 2)
        return is_leap_year(year) ? 29 : 28;
    return d[month - 1];
}

bool is_valid(const Date &d)
{
    if (d.month < 1 || d.month > 12)
        return false;
    if (d.day < 1 || d.day > days_in_month(d.year, d.month))
        return false;
    return true;
}

Date today()
{
    std::time_t t = std::time(nullptr);
    std::tm tm{};
#if defined(_WIN32)
    localtime_s(&tm, &t);
#else
    localtime_r(&t, &tm);
#endif
    return {tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday};
}

int weekday(const Date &d)
{
    // приводим к 0=пн..6=вс
    static const int t[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
    int y = d.year, m = d.month;
    if (m < 3)
        y -= 1;
    int dow_sun = (y + y / 4 - y / 100 + y / 400 + t[m - 1] + d.day) % 7;
    return (dow_sun + 6) % 7;
}

int first_weekday(int year, int month)
{
    if (month < 1 || month > 12)
        return 0;
    return weekday(Date{year, month, 1}) + 1; // 0..6 -> 1..7
}

MonthInfo month_info(int year, int month)
{
    MonthInfo info;
    info.year = year;
    info.month = month;
    info.days = days_in_month(year, month);
    info.first_weekday = first_weekday(year, month);
    return info;
}

Date add_days(const Date &d, int n)
{
    return civil_from_days(days_from_civil(d.year, d.month, d.day) + n);
}

Date add_months(const Date &d, int n)
{
    int total = d.year * 12 + (d.month - 1) + n;
    int y = total / 12;
    int m = total % 12;
    if (m < 0)
    {
        m += 12;
        y -= 1;
    }
    int day = std::min(d.day, days_in_month(y, m + 1));
    return {y, m + 1, day};
}

int days_between(const Date &a, const Date &b)
{
    return static_cast<int>(
        days_from_civil(b.year, b.month, b.day) -
        days_from_civil(a.year, a.month, a.day));
}

std::string date_to_string(const Date &d)
{
    char buf[16];
    std::snprintf(buf, sizeof(buf), "%04d-%02d-%02d", d.year, d.month, d.day);
    return buf;
}

bool date_from_string(const std::string &s, Date &out)
{
    int y, m, d;
    // год-месяц-день
    if (std::sscanf(s.c_str(), "%d-%d-%d", &y, &m, &d) == 3)
    {
        Date t{y, m, d};
        if (!is_valid(t))
            return false;
        out = t;
        return true;
    }
    // день-месяц-год
    if (std::sscanf(s.c_str(), "%d.%d.%d", &d, &m, &y) == 3)
    {
        Date t{y, m, d};
        if (!is_valid(t))
            return false;
        out = t;
        return true;
    }
    return false;
}

const char *month_name(int month)
{
    static const char *n[] = {
        "Январь", "Февраль", "Март", "Апрель", "Май", "Июнь",
        "Июль", "Август", "Сентябрь", "Октябрь", "Ноябрь", "Декабрь"};
    if (month < 1 || month > 12)
        return "?";
    return n[month - 1];
}

const char *weekday_short(int wd)
{
    static const char *n[] = {"Пн", "Вт", "Ср", "Чт", "Пт", "Сб", "Вс"};
    if (wd < 0 || wd > 6)
        return "?";
    return n[wd];
}
