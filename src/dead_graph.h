#ifndef DEAD_GRAPH
#define DEAD_GRAPH
#include "Graph_lib/GUI.h"
#include "design.h"

class MainScreen;

// Кнопка ближайшего дедлайна на правой панели
class DeadlButton : public Graph_lib::Button
{
public:
    
    DeadlButton(Graph_lib::Point xy,const int w,const int h, const std::string& deadline,
                int task_id, MainScreen* owner);

    static void callback_dl(Graph_lib::Address pw, Graph_lib::Address ptr);

    void on_click_dl();

private:

    int task_id;       // ID задачи, к которой относится дедлайн
    MainScreen* owner; // главный экран, чтобы открыть меню записи

};

#endif
