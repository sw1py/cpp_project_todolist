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

int RightPanel::get_number_deadline()
{
    return count_of_deadline;
}

RightPanel::RightPanel(int num_dead):
count_of_deadline(num_dead)
{
    for (int i = 0; i < count_of_deadline; ++i)
    {   
        Graph_lib::Point shift {0, i * MSStyle::h_deadline};
        DeadlButton* db
        {   
            new DeadlButton {MSStyle::first_design_point + shift, MSStyle::w_deadline, MSStyle::h_deadline, "GAVNOO", i }
        };
        right_panel.push_back(db);
    }
}

void RightPanel::set_number_deadline(int count_dl)
{
    count_of_deadline = count_dl;
}

