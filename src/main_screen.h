#ifndef TO_DO_LIST_GRAPH
#define TO_DO_LIST_GRAPH
#include "calendar_zaglushki/month.h"
#include "screen.h"
#include "Graph_lib/Graph.h"
#include "design.h"
#include "day.h"
#include "graphmonth.h"
#include "dead_graph.h"

class MainScreen : public Screen
{
public:  
    MainScreen(Graph_lib::Window& window, Date ld, int num_t, int num_r, RightPanel& right_panel, GraphMonth& our_month);    
    
    void attach_to() override;
    void detach_from() override;

    void refresh() override;

    void set_number_of_tasks(int new_number_of_tasks);
    void set_number_records(int new_number_of_records);

    int get_number_of_tasks();
    int get_number_of_records();
    
    const Date& get_date();

    void set_date(const Date& date);

    void change_another_dl_count(int new_dl_count);

protected:

private:
    
    
    Graph_lib::Window& window_ref;

    Date local_date;
    
    int number_of_tasks;
    int number_of_records;

    RightPanel& my_panel;
    GraphMonth& our_month_graph;

    Graph_lib::Line right_separator;
    Graph_lib::Line high_separator;
    Graph_lib::Line low_separator;
    Graph_lib::Line upper_board;
    Graph_lib::Line lower_board;
    Graph_lib::Line left_board;
    Graph_lib::Line right_board;

};


#endif
