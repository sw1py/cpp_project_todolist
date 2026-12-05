#ifndef DEADLINES_H
#define DEADLINES_H

#include <string>

struct Deadline
{
    std::string date; // дд.мм.гггг
    std::string time; // чч:мм
};

bool is_valid_deadline(const Deadline& deadline);

#endif
