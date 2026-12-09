#include "graphmonth.h"
#include "main_screen.h"

GraphMonth::GraphMonth(new_Date ld) :
month_name_graph(CalStyle::ll_month_name, "")
{
    set_date(ld);
}

void GraphMonth::set_date(const new_Date& date)
{
    local_date = date;
    our_form = month_info(local_date.year, local_date.month);
    month_name_graph.set_label(std::string(month_name(local_date.month)) + " " +
                               std::to_string(local_date.year));
}

MonthInfo GraphMonth::get_month_format()
{
    return our_form;
}

void GraphMonth::set_month_format(MonthInfo form)
{
    our_form = form;
}

MonthButton::MonthButton(Graph_lib::Point position, const std::string& label, int step, MainScreen& owner)
    : Button(position, CalStyle::month_button_w, CalStyle::month_button_h, label, click),
      step(step), owner(owner)
{
}

void MonthButton::click(Graph_lib::Address, Graph_lib::Address button)
{
    auto& month_button = Graph_lib::reference_to<MonthButton>(button);
    month_button.owner.change_month(month_button.step);
}
