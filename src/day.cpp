#include "day.h"
#include "main_screen.h"
#include "design.h"

Day::Day(Graph_lib::Point xy,const int w,const int h, const std::string& s,
const int day_number, MainScreen* owner):
Graph_lib::Button(xy, w, h, s, day_callback), day_number(day_number),
owner(owner),
task_box {{xy.x + DayStyle::task_icon_x, xy.y + h - DayStyle::icon_bottom_shift},
          DayStyle::icon_size, DayStyle::icon_size},
task_text {{xy.x + DayStyle::task_icon_x + DayStyle::count_x_shift, xy.y + h - DayStyle::icon_bottom_shift + DayStyle::icon_size}, ""},
note_box {{xy.x + DayStyle::note_icon_x, xy.y + h - DayStyle::icon_bottom_shift},
          DayStyle::icon_size, DayStyle::icon_size},
note_text {{xy.x + DayStyle::note_icon_x + DayStyle::count_x_shift, xy.y + h - DayStyle::icon_bottom_shift + DayStyle::icon_size}, ""}
{
    // Левый верхний угол пиктограмм
    const int task_x = xy.x + DayStyle::task_icon_x;
    const int note_x = xy.x + DayStyle::note_icon_x;
    const int icon_y = xy.y + h - DayStyle::icon_bottom_shift;
    const int size = DayStyle::icon_size;

    // Галочка из двух отрезков
    task_check.add({task_x + 2, icon_y + size / 2}, {task_x + size / 2, icon_y + size - 2});
    task_check.add({task_x + size / 2, icon_y + size - 2}, {task_x + size - 1, icon_y + 1});

    // Две строчки на листке
    note_lines.add({note_x + 2, icon_y + 3}, {note_x + size - 2, icon_y + 3});
    note_lines.add({note_x + 2, icon_y + 6}, {note_x + size - 2, icon_y + 6});

    task_text.set_font_size(DayStyle::count_font_size);

    note_box.set_color(Graph_lib::Color::dark_blue);
    note_lines.set_color(Graph_lib::Color::dark_blue);
    note_text.set_color(Graph_lib::Color::dark_blue);
    note_text.set_font_size(DayStyle::count_font_size);
}

void Day::set_counts(int tasks, int notes, int done, int overdue)
{
    task_count = tasks;
    note_count = notes;

    // Есть просроченная задача — красный, все выполнены — зелёный, иначе чёрный.
    Graph_lib::Color color = Graph_lib::Color::black;
    if (overdue > 0)
        color = Graph_lib::Color::red;
    else if (tasks > 0 && done == tasks)
        color = Graph_lib::Color::dark_green;
    task_box.set_color(color);
    task_check.set_color(color);
    task_text.set_color(color);

    task_text.set_label(std::to_string(task_count));
    note_text.set_label(std::to_string(note_count));
}

void Day::attach_icons(Graph_lib::Window& win)
{
    if (task_count > 0) // Пиктограмму задач рисуем, только если задачи есть.
    {
        win.attach(task_box);
        win.attach(task_check);
        win.attach(task_text);
    }

    if (note_count > 0) // Пиктограмму заметок рисуем, только если заметки есть.
    {
        win.attach(note_box);
        win.attach(note_lines);
        win.attach(note_text);
    }
}

void Day::detach_icons(Graph_lib::Window& win)
{
    // detach ничего не делает, если фигура не была прикреплена
    win.detach(task_box);
    win.detach(task_check);
    win.detach(task_text);
    win.detach(note_box);
    win.detach(note_lines);
    win.detach(note_text);
}

void Day::day_callback(Graph_lib::Address, Graph_lib::Address ptr)
{
    Graph_lib::reference_to<Day>(ptr).on_click_day();
}

void Day::on_click_day()
{
    new_Date selected = owner->get_date();
    selected.day = day_number;
    owner->set_date(selected);
    ListScreen& list = owner->get_list_screen_ref();
    list.set_date(selected);
    owner->detach_from();
    list.attach_to();
}
