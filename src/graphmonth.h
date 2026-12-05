#ifndef GRAPHMONTH
#define GRAPHMONTH

#include "backend/Task.h"
#include "day.h"

class GraphMonth
{
public:
    void attach(Graph_lib::Window& window, const std::function<void(new_Date)>& open_day);
    void refresh(new_Date month, new_Date today, const std::vector<Task>& tasks);

private:
    Graph_lib::Vector_ref<Day> days;
};

#endif
