#include "deadlines.h"
#include <ctime>

Deadline current_moment()
{
    std::time_t now = std::time(nullptr);
    if (now == static_cast<std::time_t>(-1)) return {};
    std::tm* local = std::localtime(&now);
    if (!local) return {};
    char date[16], time[6];
    if (std::strftime(date, sizeof(date), "%d.%m.%Y", local) == 0 ||
        std::strftime(time, sizeof(time), "%H:%M", local) == 0) return {};
    return {date, time};
}

std::string deadline_key(const Deadline& deadline)
{
    return deadline.date.substr(6, 4) + deadline.date.substr(3, 2) +
           deadline.date.substr(0, 2) + deadline.time;
}

bool is_valid_deadline(const Deadline& deadline)
{
    new_Date date;
    const std::string& time = deadline.time;
    if (!date_from_string(deadline.date, date) ||
        time.size() != 5 || time[2] != ':')
    {
        return false;
    }

    const std::string hours = time.substr(0, 2);
    const std::string minutes = time.substr(3, 2);

    return (hours + minutes).find_first_not_of("0123456789") == std::string::npos &&
           hours <= "23" && minutes <= "59";
}

bool days_left(const Deadline &deadline, int &days, const new_Date &from)
{
    new_Date date;
    if (!date_from_string(deadline.date, date) || !is_valid(from)) // проверка обеих дат
    {
        return false;
    }

    days = days_between(from, date);
    return true;
}
