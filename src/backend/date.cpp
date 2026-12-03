#include "date.h"

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <ctime>
#include <stdexcept>

// Преобразует дату в номер дня относительно 01.01.1970 (алгоритм Howard Hinnant).
static int64_t days_from_civil(int y, int m, int d)
{
    y -= (m <= 2); // Январь и февраль считаются последними месяцами предыдущего года.
    const int64_t era = y / 400; // Корректная дата даёт неотрицательный y.
    const unsigned yoe = static_cast<unsigned>(y - era * 400);
    const int month_from_march = (m > 2 ? m - 3 : m + 9); // Март получает номер 0.
    const unsigned doy = static_cast<unsigned>((153 * month_from_march + 2) / 5 + d - 1);
    const unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + static_cast<int64_t>(doe) - 719468;
}

bool operator==(const new_Date &a, const new_Date &b)
{
    return a.year == b.year && a.month == b.month && a.day == b.day; // Сравнение всех частей даты.
}
bool operator!=(const new_Date &a, const new_Date &b)
{
    return !(a == b); // Даты различаются, если отличается хотя бы одна часть.
}
bool operator<(const new_Date &a, const new_Date &b)
{
    if (a.year != b.year) // Если годы разные, более раннюю дату определяет год.
    {
        return a.year < b.year;
    }
    if (a.month != b.month) // В одном году сначала сравниваем месяцы.
    {
        return a.month < b.month;
    }
    return a.day < b.day; // В одном месяце сравниваем дни.
}

bool is_leap_year(int year)
{
    if (year < 1 || year > 9999) // Проверка диапазона года.
    {
        return false;
    }

    // Проверка, что год делится на 4. Для вековых годов нужна делимость на 400.
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int days_in_month(int year, int month)
{
    static const int d[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (year < 1 || year > 9999 || month < 1 || month > 12) // Проверка диапазонов года и месяца.
    {
        return 0;
    }
    if (month == 2 && is_leap_year(year)) // Проверка, что в этом феврале есть 29-е число.
    {
        return 29;
    }
    return d[month - 1];
}

bool is_valid(const new_Date &d)
{
    // Проверка номера дня. При ошибке в месяце или годе days_in_month вернёт 0.
    return d.day >= 1 && d.day <= days_in_month(d.year, d.month);
}

new_Date today()
{
    const std::time_t t = std::time(nullptr);
    if (t == static_cast<std::time_t>(-1)) // Проверка, удалось ли прочитать системное время.
    {
        return {0, 0, 0};
    }

    std::tm tm{};
#if defined(_WIN32) // Выбор версии функции для Windows.
    const bool converted = localtime_s(&tm, &t) == 0; // Проверка результата преобразования.
#else
    const bool converted = localtime_r(&t, &tm) != nullptr; // Проверка результата преобразования.
#endif
    if (!converted) // Проверка, удалось ли получить местную дату.
    {
        return {0, 0, 0};
    }
    return {tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday};
}

int weekday(const new_Date &d)
{
    if (!is_valid(d)) // Проверка даты перед обращением к элементу массива по номеру месяца.
    {
        return -1;
    }

    // приводим к 0=пн..6=вс
    static const int t[] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
    int y = d.year, m = d.month;
    if (m < 3) // Для января и февраля формула использует предыдущий год.
    {
        y -= 1;
    }
    int dow_sun = (y + y / 4 - y / 100 + y / 400 + t[m - 1] + d.day) % 7;
    return (dow_sun + 6) % 7;
}

int first_weekday(int year, int month)
{
    // Переводим 0..6 в 1..7. Код ошибки -1 превращается в 0.
    return weekday(new_Date{year, month, 1}) + 1;
}

MonthInfo month_info(int year, int month)
{
    return {days_in_month(year, month), first_weekday(year, month)};
}

new_Date add_months(const new_Date &d, int n)
{
    if (!is_valid(d)) // Проверка исходной даты.
    {
        return {0, 0, 0};
    }

    // Берём широкий тип, чтобы сложение работало даже при очень большом сдвиге.
    const int64_t total = static_cast<int64_t>(d.year) * 12 + (d.month - 1) + n;
    if (total < 12 || total >= 10000 * 12) // Проверка, что целевой год остаётся в диапазоне 1..9999.
    {
        return {0, 0, 0};
    }

    const int year = static_cast<int>(total / 12);
    const int month = static_cast<int>(total % 12) + 1;
    // Если в новом месяце меньше дней, берём его последний день.
    const int day = std::min(d.day, days_in_month(year, month));
    return {year, month, day};
}

int days_between(const new_Date &a, const new_Date &b)
{
    if (!is_valid(a) || !is_valid(b)) // Проверка обеих дат перед вычислением разницы.
    {
        throw std::invalid_argument("Некорректная дата");
    }

    return static_cast<int>(
        days_from_civil(b.year, b.month, b.day) -
        days_from_civil(a.year, a.month, a.day));
}

std::string date_to_string(const new_Date &d)
{
    if (!is_valid(d)) // Проверка, что дату можно записать в формате ДД.ММ.ГГГГ.
    {
        return "";
    }

    char buf[16];
    std::snprintf(buf, sizeof(buf), "%02d.%02d.%04d", d.day, d.month, d.year);
    return buf;
}

bool date_from_string(const std::string &s, new_Date &out)
{
    if (s.size() != 10 || s[2] != '.' || s[5] != '.') // Проверка длины и положения точек.
    {
        return false;
    }

    const std::string day = s.substr(0, 2);
    const std::string month = s.substr(3, 2);
    const std::string year = s.substr(6, 4);
    if ((day + month + year).find_first_not_of("0123456789") != std::string::npos) // Проверка цифр.
    {
        return false;
    }

    const new_Date date{std::stoi(year), std::stoi(month), std::stoi(day)};
    if (!is_valid(date)) // Проверка, что такая дата существует в календаре.
    {
        return false;
    }

    out = date;
    return true;
}

const char *month_name(int month)
{
    static const char *n[] = {
        "Январь", "Февраль", "Март", "Апрель", "Май", "Июнь",
        "Июль", "Август", "Сентябрь", "Октябрь", "Ноябрь", "Декабрь"};
    if (month < 1 || month > 12) // Проверка, что номер месяца подходит для массива названий.
    {
        return "?";
    }
    return n[month - 1];
}

const char *weekday_short(int wd)
{
    static const char *n[] = {"Пн", "Вт", "Ср", "Чт", "Пт", "Сб", "Вс"};
    if (wd < 0 || wd > 6) // Проверка, что номер дня недели подходит для массива названий.
    {
        return "?";
    }
    return n[wd];
}
