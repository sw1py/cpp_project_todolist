#ifndef GRAPHMONTH
#define GRAPHMONTH

#include "day.h"
#include "utils.h"
#include "design.h"

struct MonthFormat
{
    int first_week_day;
    int count_day_month;
};

class GraphMonth
{
public:

    GraphMonth(MonthFormat form); //может быть поменять на константные штуки
    void set_month_format(MonthFormat form);
    MonthFormat get_month_format();

    Graph_lib::Vector_ref<Day> days;

private:

    MonthFormat our_form;//тоже быть может поменять на константные штуки

};

#endif
