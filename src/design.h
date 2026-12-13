#ifndef DESIGN
#define DESIGN
#include <array>
#include <string>
#include "Graph_lib/Graph.h"
#include "utils.h"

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
    inline constexpr int month_button_w {36};
    inline constexpr int month_button_h {30};
    inline constexpr int weekday_y {124};
    inline constexpr int weekday_font_size {16};
    inline constexpr int weekday_inset {25};
    inline const Graph_lib::Font weekday_font {Graph_lib::Font::helvetica};
    
    inline constexpr int day_h {65};
    inline constexpr int day_w {70};
    inline constexpr int w_lt_first_day {10};
    inline constexpr int h_lt_first_day {145};

    inline const Graph_lib::Point lt_first_day {w_lt_first_day, h_lt_first_day};
    inline const Graph_lib::Point ll_month_name {month_name_w_shift, month_name_h_shift};
    inline const Graph_lib::Point prev_month_position {402, 44};
    inline const Graph_lib::Point next_month_position {448, 44};
    inline const std::array<const char*, Utils::days_in_week> weekday_names {
        "пн", "вт", "ср", "чт", "пт", "сб", "вс"
    };
    inline const Graph_lib::Point left_point_cal_sep {0, calendar_high_shift};
    inline const Graph_lib::Point right_point_cal_sep {w_size - MSStyle::right_shift, calendar_high_shift};
}

namespace LSStyle
{
    inline constexpr int margin {20};
    inline constexpr int back_width {80};
    inline constexpr int back_height {30};
    inline constexpr int header_bottom {62};
    inline constexpr int column_gap {24};
    inline constexpr int column_width {(w_size - 2 * margin - column_gap) / 2};
    inline constexpr int notes_x {margin + column_width + column_gap};
    inline constexpr int heading_y {88};
    inline constexpr int list_y {100};
    inline constexpr int add_button_height {32};
    inline constexpr int add_button_y {h_size - margin - add_button_height};
    inline constexpr int list_height {add_button_y - list_y - 10};

    inline const Graph_lib::Point back_position {margin, 16};
    inline const Graph_lib::Point date_position {margin + back_width + 20, 38};
    inline const Graph_lib::Point header_left {margin, header_bottom};
    inline const Graph_lib::Point header_right {w_size - margin, header_bottom};
    inline const Graph_lib::Point column_top {w_size / 2, heading_y};
    inline const Graph_lib::Point column_bottom {w_size / 2, h_size - margin};
}

namespace TSStyle
{
    inline constexpr int margin {LSStyle::margin};
    inline constexpr int field_width {w_size - 2 * margin};
    inline constexpr int field_height {28};
    inline constexpr int time_x {220};
    inline constexpr int save_width {130};
    inline constexpr int save_y {h_size - margin - 34};

    // Строка с категорией и флажком «Важно»
    inline constexpr int description_height {170};
    inline constexpr int category_y {365};
    inline constexpr int category_w {180};
    inline constexpr int important_x {220};
    inline constexpr int important_w {100};
    inline constexpr int new_category_x {330};
    inline constexpr int new_category_w {120};
    inline constexpr int add_category_x {new_category_x + new_category_w + 5};
    inline constexpr int add_category_w {30};
    inline constexpr int rename_category_x {add_category_x + add_category_w + 5};
    inline constexpr int rename_category_w {70};
    inline constexpr int remove_category_x {rename_category_x + rename_category_w + 5};
    inline constexpr int remove_category_w {w_size - margin - remove_category_x};
    inline const Graph_lib::Point category_label {margin, 358};
    inline const Graph_lib::Point new_category_label {new_category_x, 358};
}

// Пиктограммы в клетке дня
namespace DayStyle
{
    inline constexpr int icon_size {10};
    inline constexpr int icon_bottom_shift {18}; // от нижнего края клетки до верха пиктограммы
    inline constexpr int task_icon_x {10};
    inline constexpr int note_icon_x {40};
    inline constexpr int count_x_shift {14};      // от пиктограммы до числа
    inline constexpr int count_font_size {12};
}

// Кнопки над дедлайнами на правой панели
namespace RPStyle
{
    inline constexpr int x {w_size - MSStyle::right_shift + 10};
    inline constexpr int button_w {130};
    inline constexpr int button_h {30};
    inline constexpr int overdue_y {30};
    inline constexpr int stats_y {70};
    inline constexpr int important_y {110};
    inline const Graph_lib::Point deadlines_title {x, 265};
}

// Меню записи
namespace RMStyle
{
    inline constexpr int margin {LSStyle::margin};
    inline constexpr int button_w {250};
    inline constexpr int button_h {36};
    inline constexpr int first_button_y {200};
    inline constexpr int button_step {46};
    inline constexpr int error_y {350};
    inline const Graph_lib::Point title_position {margin, 100};
    inline const Graph_lib::Point info_position {margin, 135};
    inline const Graph_lib::Point status_position {margin, 165};
}

// Экран просроченных задач
namespace OSStyle
{
    inline constexpr int margin {LSStyle::margin};
    inline constexpr int list_y {80};
    inline constexpr int list_h {270};
    inline constexpr int list_w {w_size - 2 * margin};
    inline constexpr int field_y {385};
    inline constexpr int field_h {28};
    inline constexpr int date_w {150};
    inline constexpr int time_x {190};
    inline constexpr int time_w {100};
    inline constexpr int button_y {430};
    inline constexpr int button_w {170};
    inline constexpr int button_h {34};
    inline constexpr int reschedule_x {margin + button_w + 20};
    inline constexpr int message_y {480};
    inline const Graph_lib::Point date_label {margin, 378};
    inline const Graph_lib::Point time_label {time_x, 378};
}

// Экран статистики
namespace SSStyle
{
    inline constexpr int margin {LSStyle::margin};
    inline constexpr int list_y {200};
    inline constexpr int list_h {h_size - list_y - margin};
    inline constexpr int list_w {w_size - 2 * margin};
    inline const Graph_lib::Point total_position {margin, 100};
    inline const Graph_lib::Point done_position {margin, 130};
    inline const Graph_lib::Point missed_position {margin, 165};
    inline const Graph_lib::Point by_category_position {margin, 192};
}

void set_line_style(Graph_lib::Line& line, int count_of_pixel, Graph_lib::Line_style::Line_style_type any);

#endif
