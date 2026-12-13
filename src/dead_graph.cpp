#include "dead_graph.h"
#include "main_screen.h"

DeadlButton::DeadlButton(Graph_lib::Point xy, const int w,const int h, const std::string& deadline,
                         int task_id, MainScreen* owner):
Graph_lib::Button(xy, w, h, deadline, &DeadlButton::callback_dl),
task_id(task_id), owner(owner)
{}

void DeadlButton::callback_dl(Graph_lib::Address, Graph_lib::Address ptr)
{
    Graph_lib::reference_to<DeadlButton>(ptr).on_click_dl();
}

void DeadlButton::on_click_dl()
{
    // Открываем меню задачи. После него возвращаемся на главный экран.
    owner->open_record_menu(task_id, true, owner);
}
