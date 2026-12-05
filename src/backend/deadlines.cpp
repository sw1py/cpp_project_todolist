#include "deadlines.h"
#include "date.h"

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
