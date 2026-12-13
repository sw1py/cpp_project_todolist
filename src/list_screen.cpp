#include "list_screen.h"
#include "design.h"
#include "main_screen.h"

ListScreen::ListScreen(Graph_lib::Window& window, MainScreen* main_scr, AppData& app_data):
window_ref(window), main_scr_pd(main_scr), data(app_data),
high_separator {LSStyle::header_left, LSStyle::header_right},
column_separator {LSStyle::column_top, LSStyle::column_bottom},
back_button {LSStyle::back_position, LSStyle::back_width, LSStyle::back_height,
             "Back", main_scr, this},
date_title {LSStyle::date_position, ""},
tasks_title {{LSStyle::margin, LSStyle::heading_y}, "Задачи"},
notes_title {{LSStyle::notes_x, LSStyle::heading_y}, "Заметки"},
task_list {{LSStyle::margin, LSStyle::list_y}, LSStyle::column_width, LSStyle::list_height, task_selected},
note_list {{LSStyle::notes_x, LSStyle::list_y}, LSStyle::column_width, LSStyle::list_height, note_selected},
add_task_button {{LSStyle::margin, LSStyle::add_button_y}, LSStyle::column_width,
                 LSStyle::add_button_height, "Добавить задачу", add_task_clicked},
add_note_button {{LSStyle::notes_x, LSStyle::add_button_y}, LSStyle::column_width,
                 LSStyle::add_button_height, "Добавить заметку", add_note_clicked},
task_screen {window, *this, *main_scr, app_data}
{
    set_line_style(high_separator, Style::separator_pixel_count, Graph_lib::Line_style::solid);
    set_line_style(column_separator, Style::separator_pixel_count, Graph_lib::Line_style::solid);
    date_title.set_font_size(20);

    window_ref.attach(back_button);
    window_ref.attach(task_list);
    window_ref.attach(note_list);
    window_ref.attach(add_task_button);
    window_ref.attach(add_note_button);
    task_list.set_callback_data(this);
    note_list.set_callback_data(this);
    add_task_button.set_callback_data(this);
    add_note_button.set_callback_data(this);
    back_button.hide();
    task_list.hide();
    note_list.hide();
    add_task_button.hide();
    add_note_button.hide();
}

void ListScreen::set_date(const new_Date& date)
{
    ls_date = date;
}

void ListScreen::attach_to()
{   
    const std::string date = date_to_string(ls_date);
    date_title.set_label(date);
    task_list.clear();
    note_list.clear();

    // Задачи и заметки этого дня берём из бэкенда.
    // В строке списка храним ID записи, чтобы открыть по нему меню записи.
    const std::vector<Task> tasks = tasks_created_on(data.tasks, date);
    for (const Task& task : tasks)
    {
        std::string line = task.get_title();
        if (task.is_important())
            line = "! " + line;
        if (task.is_done())
            line += " (сделано)";
        task_list.add_line(line, task.get_id());
    }
    if (tasks.empty())
        task_list.add_line("Нет задач");

    const std::vector<Note> notes = notes_created_on(data.notes, date);
    for (const Note& note : notes)
        note_list.add_line(note.get_title(), note.get_id());
    if (notes.empty())
        note_list.add_line("Нет заметок");

    window_ref.attach(high_separator);
    window_ref.attach(column_separator);
    window_ref.attach(date_title);
    window_ref.attach(tasks_title);
    window_ref.attach(notes_title);
    task_list.show();
    note_list.show();
    add_task_button.show();
    add_note_button.show();
    back_button.show();
}
    
void ListScreen::detach_from()
{
    window_ref.detach(high_separator);
    window_ref.detach(column_separator);
    window_ref.detach(date_title);
    window_ref.detach(tasks_title);
    window_ref.detach(notes_title);
    task_list.hide();
    note_list.hide();
    add_task_button.hide();
    add_note_button.hide();
    back_button.hide();
}
    
void ListScreen::refresh()
{
    detach_from();
    attach_to();
}

void ListScreen::task_selected(Graph_lib::Address, Graph_lib::Address owner)
{
    auto& screen = Graph_lib::reference_to<ListScreen>(owner);
    const int record = screen.task_list.selected_record();
    if (record > 0) // record — это ID задачи
        screen.main_scr_pd->open_record_menu(record, true, &screen);
}

void ListScreen::note_selected(Graph_lib::Address, Graph_lib::Address owner)
{
    auto& screen = Graph_lib::reference_to<ListScreen>(owner);
    const int record = screen.note_list.selected_record();
    if (record > 0) // record — это ID заметки
        screen.main_scr_pd->open_record_menu(record, false, &screen);
}

void ListScreen::add_task_clicked(Graph_lib::Address, Graph_lib::Address owner)
{
    Graph_lib::reference_to<ListScreen>(owner).open_card(true, -1);
}

void ListScreen::add_note_clicked(Graph_lib::Address, Graph_lib::Address owner)
{
    Graph_lib::reference_to<ListScreen>(owner).open_card(false, -1);
}

bool ListScreen::open_card(bool is_task, int index)
{
    if (task_screen.prepare(ls_date, is_task, index))
    {
        detach_from();
        task_screen.attach_to();
        return true;
    }
    return false;
}
