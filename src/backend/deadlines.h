#ifndef DEADLINES_H
#define DEADLINES_H

#include <string>

#include "date.h"

struct Deadline
{
    std::string date; // дд.мм.гггг
    std::string time; // чч:мм
};

bool is_valid_deadline(const Deadline& deadline);

bool days_left(const Deadline &deadline, int &days, const new_Date &from = today());

#endif
