#ifndef DESIGN
#define DESIGN
#include <string>
#include "Graph_lib/Graph.h"

inline constexpr int w_size {650};
inline constexpr int h_size {550};

namespace Style
{
    inline const Graph_lib::Point screen_place {100, 100};

    inline const std::string program_name {"ToDoList"};

    inline constexpr int separator_pixel_count {2};
    inline constexpr int border_pixel_count {3};

    inline const Graph_lib::Point left_point_upper_board {0, 0};
    inline const Graph_lib::Point right_point_upper_board {w_size, 0};

    inline const Graph_lib::Point left_point_lower_board {0, h_size};
    inline const Graph_lib::Point right_point_lower_board {w_size, h_size};

    inline const Graph_lib::Point high_point_left_board {0, 0};
    inline const Graph_lib::Point low_point_left_board {0, h_size};

    inline const Graph_lib::Point high_point_right_board {w_size, 0};
    inline const Graph_lib::Point low_point_right_board {w_size, h_size};

}

namespace MSStyle
{
    inline constexpr int high_shift {15};
    inline constexpr int right_shift {150}; 
    inline constexpr int low_shift {15};
    inline constexpr int h_deadline {55};
    inline constexpr int w_deadline {150};
    
    inline const Graph_lib::Point left_point_low_separator {0, h_size - low_shift};
    inline const Graph_lib::Point right_point_low_separator {w_size - right_shift, h_size - low_shift};

    inline const Graph_lib::Point highest_point_right_separator {w_size - right_shift, 0};
    inline const Graph_lib::Point low_point_right_separator {w_size - right_shift, h_size};

    inline const Graph_lib::Point left_point_high_separator {0, high_shift};
    inline const Graph_lib::Point right_point_high_separator {w_size - right_shift, high_shift};

    inline const Graph_lib::Point first_design_point {500, 275};

}

namespace CalStyle
{   
    inline constexpr int calendar_table_pixel_count {1};

    inline constexpr int calendar_high_shift {80};
    inline constexpr int month_name_h_shift {70};
    inline constexpr int month_name_w_shift {40};
    
    inline constexpr int day_h {65};
    inline constexpr int day_w {70};
    inline constexpr int w_lt_first_day {10};
    inline constexpr int h_lt_first_day {145};

    inline const Graph_lib::Point lt_first_day {w_lt_first_day, h_lt_first_day};
    inline const Graph_lib::Point ll_month_name {month_name_w_shift, month_name_h_shift};
    inline const Graph_lib::Point left_point_cal_sep {0, calendar_high_shift};
    inline const Graph_lib::Point right_point_cal_sep {w_size - MSStyle::right_shift, calendar_high_shift};
}

namespace LSStyle
{

}

void set_line_style(Graph_lib::Line& line, int count_of_pixel, Graph_lib::Line_style::Line_style_type any);

#endif