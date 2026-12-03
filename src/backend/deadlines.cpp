#include "deadlines.h"

bool is_valid_deadline(const Deadline& deadline)
{
    new_Date date;
    const std::string& time = deadline.time;
    if (!date_from_string(deadline.date, date) ||
        time.size() != 5 || time[2] != ':') // Проверка календарной даты, длины времени и положения двоеточия.
    {
        return false;
    }

    const std::string hours = time.substr(0, 2);
    const std::string minutes = time.substr(3, 2);
    // Проверка, что в часах и минутах только цифры, часы до 23, а минуты до 59.
    return (hours + minutes).find_first_not_of("0123456789") == std::string::npos &&
           hours <= "23" && minutes <= "59";
}

bool days_left(const Deadline &deadline, int &days, const new_Date &from)
{
    new_Date date;
    if (!date_from_string(deadline.date, date) || !is_valid(from)) // Проверка обеих календарных дат.
    {
        return false;
    }

    days = days_between(from, date);
    return true;
}
