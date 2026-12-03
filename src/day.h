#ifndef DAY
#define DAY

#include "Graph_lib/GUI.h"

class Day : public Graph_lib::Button
{
public:
    
    Day(Graph_lib::Point xy,const int w,const int hr, const std::string s, Graph_lib::Callback cb, const int day_number);

    static void day_callback(Graph_lib::Address pw, Graph_lib::Address pt);

    void on_click_day();

protected:

    Graph_lib::Rectangle visual_day;

private:
    
    int day_number;

};


#endif