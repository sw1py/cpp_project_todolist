#ifndef DAY
#define DAY

#include "Graph_lib/GUI.h"
#include "Graph_lib/Graph.h"

class MainScreen;

class Day : public Graph_lib::Button
{
public:
    
    Day(Graph_lib::Point xy,const int w,const int hr, const std::string& s,
        const int day_number, MainScreen* owner);

    static void day_callback(Graph_lib::Address, Graph_lib::Address pt);
    void on_click_day();

    // Сколько задач и заметок в этот день. Пиктограмма рисуется, только если число больше нуля.
    // Цвет задач: красный — есть просроченная, зелёный — все выполнены, иначе чёрный.
    void set_counts(int tasks, int notes, int done, int overdue);
    void attach_icons(Graph_lib::Window& win);
    void detach_icons(Graph_lib::Window& win);

protected:

private:
    
    int day_number;

    MainScreen* owner;

    int task_count = 0;
    int note_count = 0;

    // Пиктограмма задачи: квадрат с галочкой
    Graph_lib::Rectangle task_box;
    Graph_lib::Lines task_check;
    Graph_lib::Text task_text;

    // Пиктограмма заметки: листок с двумя строчками
    Graph_lib::Rectangle note_box;
    Graph_lib::Lines note_lines;
    Graph_lib::Text note_text;

};


#endif