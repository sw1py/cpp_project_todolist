#include "dead_graph.h"
#include <iostream>

DeadlButton::DeadlButton(Graph_lib::Point xy, const int w,const int h, const std::string& deadline, int dn):
Graph_lib::Button(xy, w, h, deadline, &DeadlButton::callback_dl), deadline_number(dn)
{}

void DeadlButton::callback_dl(Graph_lib::Address pw, Graph_lib::Address ptr)
{
    Graph_lib::reference_to<DeadlButton>(ptr).on_click_dl();
}

void DeadlButton::on_click_dl()
{
    std::cout << deadline_number;
}

RightPanel::RightPanel(int num_dead):
count_of_deadline(num_dead)
{}

int RightPanel::get_number_deadline()
{
    return count_of_deadline;
}

void RightPanel::set_number_deadline(int count_dl)
{
    count_of_deadline = count_dl;
}

