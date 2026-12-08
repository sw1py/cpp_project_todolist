#ifndef GRAPHMONTH
#define GRAPHMONTH

#include "day.h"
#include "utils.h"
#include "design.h"
#include "backend/date.h"


class GraphMonth
{
public:

    GraphMonth(new_Date ld); //может быть поменять на константные штуки
    void set_month_format(MonthInfo form);
    MonthInfo get_month_format();

    Graph_lib::Text month_name_graph;

private:
    new_Date local_date;

    MonthInfo our_form; //тоже быть может поменять на константные штуки
};

#endif
