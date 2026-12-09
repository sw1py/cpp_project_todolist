#ifndef TO_DO_LIST_GRAPH
#define TO_DO_LIST_GRAPH
#include <memory>
#include <vector>
#include "backend/calendar.h"
#include "backend/date.h"
#include "backend/storage.h"
#include "screen.h"
#include "Graph_lib/Graph.h"
#include "design.h"
#include "graphmonth.h"
#include "dead_graph.h"
#include "list_screen.h"


class MainScreen : public Screen
{
public:  
    MainScreen(Graph_lib::Window& window, int num_t, int num_r);
    
    void attach_to() override;
    void detach_from() override;

    void refresh() override;

    void build_widgets();
    void rebuildDays();
    void change_month(int step);

    void set_number_of_tasks(int new_number_of_tasks);
    void set_number_records(int new_number_of_records);

    int get_number_of_tasks();
    int get_number_of_records();
    
    const new_Date& get_date();

    void set_date(const new_Date& date);

    void change_another_dl_count(int new_dl_count);

    GraphMonth& get_month_graph();

    ListScreen& get_list_screen_ref();
    bool save_records(AppData& changed);
    
protected:
    

private:
    static constexpr const char* data_filename = "todolist.json";
    
    Graph_lib::Window& window_ref;

    Calendar calendar;
    
    int number_of_tasks;
    int number_of_records;

    RightPanel my_panel;
    GraphMonth our_month_graph;
    MonthButton prev_month_button;
    MonthButton next_month_button;

    AppData data;
    ListScreen list_screen;

    std::vector<std::unique_ptr<DeadlButton>> deadline_buttons;
    std::vector<std::unique_ptr<Day>>         days;
    std::vector<std::unique_ptr<Graph_lib::Text>> weekday_labels;

    Graph_lib::Line right_separator;
    Graph_lib::Line high_separator;
    Graph_lib::Line low_separator;
    Graph_lib::Line upper_board;
    Graph_lib::Line lower_board;
    Graph_lib::Line left_board;
    Graph_lib::Line right_board;

    Graph_lib::Line calendar_high_sep;
};


#endif
