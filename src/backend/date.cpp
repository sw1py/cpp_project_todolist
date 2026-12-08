#include "date.h"

#include <algorithm>
#include <cstdio>
#include <ctime>
#include <stdexcept>
#include <string>

constexpr int min_year = 1;
constexpr int max_year = 9999;
constexpr int months_in_year = 12;
constexpr int days_in_week = 7;
constexpr int days_in_year = 365;

constexpr int DAYS_IN_MONTH[] = {
    31, 28, 31, 30, 31, 30,
    31, 31, 30, 31, 30, 31
};

constexpr int DAYS_BEFORE_MONTH[] = {
    0, 31, 59, 90, 120, 151,
    181, 212, 243, 273, 304, 334
};

static long long days_before_year(int year)
{
    const long long previous_year = year - 1;

    return previous_year * days_in_year
        + previous_year / 4
        - previous_year / 100
        + previous_year / 400;
}

// кол-во дней от начала календаря до указанной даты
static long long days_from_start(const new_Date& date)
{
    long long result = days_before_year(date.year);

    result += DAYS_BEFORE_MONTH[date.month - 1];
    result += date.day - 1;

    if (date.month > 2 && is_leap_year(date.year))
    {
        ++result;
    }

    return result;
}

bool operator==(const new_Date& a, const new_Date& b)
{
    return a.year == b.year &&
           a.month == b.month &&
           a.day == b.day;
}

bool operator!=(const new_Date& a, const new_Date& b)
{
    return !(a == b);
}

bool operator<(const new_Date& a, const new_Date& b)
{
    if (a.year != b.year)
        return a.year < b.year;

    if (a.month != b.month)
        return a.month < b.month;

    return a.day < b.day;
}

bool is_leap_year(int year)
{
    if (year < min_year || year > max_year)
        return false;

    return (year % 4 == 0 && year % 100 != 0)
           || year % 400 == 0;
}

int days_in_month(int year, int month)
{
    if (year < min_year || year > max_year ||
        month < 1 || month > months_in_year)
    {
        return 0;
    }

    if (month == 2 && is_leap_year(year))
        return 29;

    return DAYS_IN_MONTH[month - 1];
}

bool is_valid(const new_Date& date)
{
    return date.day >= 1 &&
           date.day <= days_in_month(date.year, date.month);
}

new_Date today()
{
    const std::time_t current_time = std::time(nullptr);

    if (current_time == -1)
        return {0, 0, 0};

    std::tm* local_time = std::localtime(&current_time);

    if (local_time == nullptr)
        return {0, 0, 0};

    return {
        local_time->tm_year + 1900,
        local_time->tm_mon + 1,
        local_time->tm_mday
    };
}

int weekday(const new_Date& date)
{
    if (!is_valid(date))
        return -1;

    // 01.01.0001 - понедельник
    return static_cast<int>(
        days_from_start(date) % days_in_week
    );
}

int first_weekday(int year, int month)
{
    return weekday({year, month, 1}) + 1;
}

MonthInfo month_info(int year, int month)
{
    return {
        days_in_month(year, month),
        first_weekday(year, month)
    };
}

new_Date add_months(const new_Date& date, int n)
{
    if (!is_valid(date))
        return {0, 0, 0};

    // перевод даты в общее количество месяцев
    const long long total_months =
        static_cast<long long>(date.year - 1) * months_in_year
        + (date.month - 1) + n;

    const long long max_months =
        static_cast<long long>(max_year) * months_in_year;

    if (total_months < 0 || total_months >= max_months)
        return {0, 0, 0};

    const int year = static_cast<int>(
        total_months / months_in_year
    ) + 1;

    const int month = static_cast<int>(
        total_months % months_in_year
    ) + 1;

    const int day = std::min(
        date.day,
        days_in_month(year, month)
    );

    return {year, month, day};
}

int days_between(const new_Date& a, const new_Date& b)
{
    if (!is_valid(a) || !is_valid(b))
        throw std::invalid_argument("Некорректная дата");

    return static_cast<int>(
        days_from_start(b) - days_from_start(a)
    );
}

std::string date_to_string(const new_Date& date)
{
    if (!is_valid(date))
        return "";

    char buffer[11];

    std::snprintf(
        buffer,
        sizeof(buffer),
        "%02d.%02d.%04d",
        date.day,
        date.month,
        date.year
    );

    return buffer;
}

bool date_from_string(const std::string& s, new_Date& out)
{
    if (s.size() != 10 || s[2] != '.' || s[5] != '.')
        return false;

    for (int i = 0; i < static_cast<int>(s.size()); ++i)
    {
        if (i == 2 || i == 5)
            continue;

        if (s[i] < '0' || s[i] > '9')
            return false;
    }

    const int day = std::stoi(s.substr(0, 2));
    const int month = std::stoi(s.substr(3, 2));
    const int year = std::stoi(s.substr(6, 4));

    const new_Date date{year, month, day};

    if (!is_valid(date))
        return false;

    out = date;
    return true;
}

const char* month_name(int month)
{
    static const char* names[] = {
        "Январь", "Февраль", "Март", "Апрель",
        "Май", "Июнь", "Июль", "Август",
        "Сентябрь", "Октябрь", "Ноябрь", "Декабрь"
    };

    if (month < 1 || month > months_in_year)
        return "?";

    return names[month - 1];
}

const char* weekday_short(int weekday_number)
{
    static const char* names[] = {
        "Пн", "Вт", "Ср", "Чт", "Пт", "Сб", "Вс"
    };

    if (weekday_number < 0 || weekday_number >= days_in_week)
        return "?";

    return names[weekday_number];
}

new_Date operator+(new_Date& nd1, int day)
{
    new_Date result {nd1.year, nd1.month, nd1.day + day};
    return result;
}
