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
#include "record_menu.h"
#include "overdue_screen.h"
#include "stats_screen.h"


class MainScreen : public Screen
{
public:  
    MainScreen(Graph_lib::Window& window);
    
    void attach_to() override;
    void detach_from() override;

    void refresh() override;

    void build_widgets();
    void rebuildDays();
    void change_month(int step);

    const new_Date& get_date();

    void set_date(const new_Date& date);

    ListScreen& get_list_screen_ref();
    bool save_records(AppData& changed);

    // Открывает меню записи. from — экран, на который вернёмся после меню.
    void open_record_menu(int id, bool is_task, Screen* from);

    const char* get_data_filename() const;
    
protected:
    

private:
    static constexpr const char* data_filename = "todolist.json";
    
    Graph_lib::Window& window_ref;

    Calendar calendar;
    

    GraphMonth our_month_graph;
    MonthButton prev_month_button;
    MonthButton next_month_button;

    AppData data;
    ListScreen list_screen;
    RecordMenu record_menu;
    OverdueScreen overdue_screen;
    StatsScreen stats_screen;

    // Кнопки над дедлайнами на правой панели
    static void overdue_clicked(Graph_lib::Address, Graph_lib::Address owner);
    static void stats_clicked(Graph_lib::Address, Graph_lib::Address owner);
    static void important_clicked(Graph_lib::Address, Graph_lib::Address owner);
    Graph_lib::Button overdue_button;
    Graph_lib::Button stats_button;
    Graph_lib::Check_box important_only;
    Graph_lib::Text deadlines_title;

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
