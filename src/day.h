#ifndef DAY
#define DAY

#include "backend/date.h"
#include "design.h"

class Day : public Graph_lib::ActionButton
{
public:
    Day(Graph_lib::Point position, const std::function<void(new_Date)>& on_click);
    void show_date(new_Date date, bool in_month, bool is_today, bool has_deadline);

private:
    new_Date date{};
};

#endif
