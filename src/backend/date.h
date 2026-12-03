#ifndef DATE_H // Проверка, что заголовок ещё не подключён.
#define DATE_H

#include <string>

struct new_Date
{
    int year = 1970; // 1..9999
    int month = 1; // 1..12
    int day = 1;   // 1..31
};

bool operator==(const new_Date &a, const new_Date &b);
bool operator!=(const new_Date &a, const new_Date &b);
bool operator<(const new_Date &a, const new_Date &b);

bool is_leap_year(int year);
int days_in_month(int year, int month); // 0 при некорректном годе или месяце.
bool is_valid(const new_Date &d);

new_Date today(); // Возвращает {0, 0, 0}, если системная дата недоступна.

// От 0 (понедельник) до 6 (воскресенье). Для неверной даты возвращает -1.
int weekday(const new_Date &d);

// От 1 (понедельник) до 7 (воскресенье). 0 при некорректном годе или месяце.
int first_weekday(int year, int month);

struct MonthInfo
{
    int days = 0;
    int first_weekday = 0; // 1 — понедельник, ..., 7 — воскресенье
};

// Если год или месяц некорректны, оба поля равны 0.
MonthInfo month_info(int year, int month);

// Возвращает {0, 0, 0} при неверной дате или выходе за диапазон лет.
new_Date add_months(const new_Date &d, int n);
// Для неверной даты выбрасывает std::invalid_argument.
int days_between(const new_Date &a, const new_Date &b);

std::string date_to_string(const new_Date &d); // ДД.ММ.ГГГГ. Для неверной даты возвращает "".
// Принимает дату в формате ДД.ММ.ГГГГ и записывает её в out при успехе.
bool date_from_string(const std::string &s, new_Date &out);

const char *month_name(int month); // 1..12
const char *weekday_short(int wd); // 0..6, "Пн".."Вс"

#endif
