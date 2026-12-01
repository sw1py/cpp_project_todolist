#include "month.h"

Date::Date(int year, int month, std::string n):
year(year), month(month), month_name(n) {};

const MonthFormat& get_month_format(const Date& date)
{
    MonthFormat form;
    return form;
}

const std::string& Date::get_month_name()
{
    return month_name;
}
