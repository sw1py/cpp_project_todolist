#include "graphmonth.h"
#include <iostream>

GraphMonth::GraphMonth(new_Date ld) :
month_name_graph(CalStyle::ll_month_name, month_name(ld.month)), local_date(ld)
{
    our_form = month_info(local_date.year, local_date.month);
}


MonthInfo GraphMonth::get_month_format()
{
    return our_form;
}

void GraphMonth::set_month_format(MonthInfo form)
{
    our_form = form;
    std::cout << "New count days in the month: " << our_form.days << " and " << our_form.first_weekday;
}