#ifndef GRAPHMONTH
#define GRAPHMONTH

#include "day.h"
#include "utils.h"
#include "design.h"
#include "backend/date.h"


class GraphMonth
{
public:

    GraphMonth(new_Date ld);
    void set_date(const new_Date& date);
    MonthInfo get_month_format();

    Graph_lib::Text month_name_graph;

private:
    new_Date local_date;

    MonthInfo our_form;
};

class MonthButton : public Graph_lib::Button
{
public:
    MonthButton(Graph_lib::Point position, const std::string& label, int step, MainScreen& owner);

private:
    static void click(Graph_lib::Address, Graph_lib::Address button);

    int step;
    MainScreen& owner;
};

#endif
