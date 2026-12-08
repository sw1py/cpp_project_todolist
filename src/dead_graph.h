#ifndef DEAD_GRAPH
#define DEAD_GRAPH
#include "Graph_lib/GUI.h"
#include "design.h"

class DeadlButton : public Graph_lib::Button
{
public:
    
    DeadlButton(Graph_lib::Point xy,const int w,const int h, const std::string& deadline, int dn);

    static void callback_dl(Graph_lib::Address pw, Graph_lib::Address ptr);

    void on_click_dl();

private:
    
    int deadline_number;

};

class RightPanel 
{
public:
    RightPanel(int num_dead); 

    int get_number_deadline();

    void set_number_deadline(int count_dl);

    Graph_lib::Vector_ref<DeadlButton> right_panel_vector;
private:
    
    int count_of_deadline;

};



#endif