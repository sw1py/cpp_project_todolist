#ifndef MONTH
#define MONTH
#include <string>
#include "graphmonth.h"
//На самом делел тут описан только месяц, а не вся дата, имейте ввиду
class Date
{
public:
    Date(int year, int month, std::string n);
    
    const MonthFormat& get_month_format();
    
    const std::string& get_month_name();

private:
    int year;
    int month;
    std::string month_name;
};

const MonthFormat& get_month_format(const Date& date);

#endif