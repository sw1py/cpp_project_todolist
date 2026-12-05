#ifndef DESIGN
#define DESIGN

#include "Graph_lib/Gui_extensions.h"

inline constexpr int w_size = 760;
inline constexpr int h_size = 550;

namespace Style
{
    inline const Graph_lib::Point screen_place{100, 100};
    inline const std::string program_name{"ToDoList"};

    inline const Graph_lib::Color deadline = Graph_lib::rgb(255, 207, 207);

    inline constexpr int margin = 24;
    inline constexpr int sidebar_x = 520;
    inline constexpr int sidebar_width = w_size - margin - sidebar_x;
    inline constexpr int day_width = 67;
    inline constexpr int day_height = 56;
    inline constexpr int days_in_week = 7;
    inline constexpr int calendar_width = days_in_week * day_width;
}

#endif
