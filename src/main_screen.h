#ifndef TO_DO_LIST_GRAPH
#define TO_DO_LIST_GRAPH
#include "calendar_zaglushki/month.h"
#include "screen.h"
#include "Graph_lib/Graph.h"
#include "design.h"
#include "day.h"
#include "graphmonth.h"

class MainScreen : public Screen
{
public:  
    MainScreen(Date ld, int num_t, int num_r);    
    
    void attach_to(Graph_lib::Window& win) override;
    void detach_from(Graph_lib::Window& win) override;

    void refresh() override;

    void set_number_of_tasks(int new_number_of_tasks);
    void set_number_records(int new_number_of_records);

    int get_number_of_tasks();
    int get_number_of_records();
    
    const Date& get_date();

    void set_date(const Date& date);

protected:
    
    Graph_lib::Vector_ref<Day*> days;

private:   

    Date local_date;
    
    int number_of_tasks;
    int number_of_records;

    Graph_lib::Line right_separator;
    Graph_lib::Line high_separator;
    Graph_lib::Line low_separator;
    Graph_lib::Line upper_board;
    Graph_lib::Line lower_board;
    Graph_lib::Line left_board;
    Graph_lib::Line right_board;

};


#endif