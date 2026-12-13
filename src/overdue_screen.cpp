#include "overdue_screen.h"
#include "design.h"
#include "main_screen.h"
#include "backend/Overdue_deadline.h"

OverdueScreen::OverdueScreen(Graph_lib::Window& window, MainScreen& main, AppData& app_data)
    : window_ref(window), main_screen(main), data(app_data),
      high_separator {LSStyle::header_left, LSStyle::header_right},
      back_button {LSStyle::back_position, LSStyle::back_width, LSStyle::back_height,
                   "Back", &main, this},
      heading {LSStyle::date_position, "Просроченные задачи"},
      task_list {{OSStyle::margin, OSStyle::list_y}, OSStyle::list_w, OSStyle::list_h, task_selected},
      date_label {OSStyle::date_label, "Новая дата (ДД.ММ.ГГГГ)"},
      time_label {OSStyle::time_label, "Время (ЧЧ:ММ)"},
      date_input {{OSStyle::margin, OSStyle::field_y}, OSStyle::date_w, OSStyle::field_h, ""},
      time_input {{OSStyle::time_x, OSStyle::field_y}, OSStyle::time_w, OSStyle::field_h, ""},
      done_button {{OSStyle::margin, OSStyle::button_y}, OSStyle::button_w, OSStyle::button_h,
                   "Выполнено", done_callback},
      reschedule_button {{OSStyle::reschedule_x, OSStyle::button_y}, OSStyle::button_w, OSStyle::button_h,
                         "Перенести", reschedule_callback},
      message_output {{OSStyle::margin, OSStyle::message_y}, OSStyle::list_w, 34, ""}
{
    set_line_style(high_separator, Style::separator_pixel_count, Graph_lib::Line_style::solid);
    heading.set_font_size(20);
    time_label.set_font_size(12);
    date_label.set_font_size(12);

    window_ref.attach(back_button);
    window_ref.attach(task_list);
    window_ref.attach(date_input);
    window_ref.attach(time_input);
    window_ref.attach(done_button);
    window_ref.attach(reschedule_button);
    window_ref.attach(message_output);
    task_list.set_callback_data(this);
    done_button.set_callback_data(this);
    reschedule_button.set_callback_data(this);

    back_button.hide();
    task_list.hide();
    date_input.hide();
    time_input.hide();
    done_button.hide();
    reschedule_button.hide();
    message_output.hide();
}

void OverdueScreen::fill_list()
{
    task_list.clear();
    const std::vector<Task> overdue = get_overdue(data);
    for (const Task& task : overdue)
    {
        const Deadline& deadline = task.get_deadline();
        // В строке храним ID задачи.
        task_list.add_line(task.get_title() + "  (" + deadline.date + " " + deadline.time + ")",
                           task.get_id());
    }
    if (overdue.empty())
        task_list.add_line("Нет просроченных задач");

    date_input.put("");
    time_input.put("");
}

void OverdueScreen::attach_to()
{
    fill_list();
    message_output.put("");

    window_ref.attach(high_separator);
    window_ref.attach(heading);
    window_ref.attach(date_label);
    window_ref.attach(time_label);
    back_button.show();
    task_list.show();
    date_input.show();
    time_input.show();
    done_button.show();
    reschedule_button.show();
}

void OverdueScreen::detach_from()
{
    window_ref.detach(high_separator);
    window_ref.detach(heading);
    window_ref.detach(date_label);
    window_ref.detach(time_label);
    back_button.hide();
    task_list.hide();
    date_input.hide();
    time_input.hide();
    done_button.hide();
    reschedule_button.hide();
    message_output.hide();
}

void OverdueScreen::refresh()
{
    detach_from();
    attach_to();
}

void OverdueScreen::task_selected(Graph_lib::Address, Graph_lib::Address owner)
{
    Graph_lib::reference_to<OverdueScreen>(owner).put_selected_deadline();
}

void OverdueScreen::done_callback(Graph_lib::Address, Graph_lib::Address owner)
{
    Graph_lib::reference_to<OverdueScreen>(owner).complete();
}

void OverdueScreen::reschedule_callback(Graph_lib::Address, Graph_lib::Address owner)
{
    Graph_lib::reference_to<OverdueScreen>(owner).reschedule();
}

void OverdueScreen::put_selected_deadline()
{
    // Подставляем старый срок, чтобы его было удобно поправить.
    const int index = data.record_index(task_list.selected_record(), true);
    if (index < 0)
        return;

    const Deadline& deadline = data.tasks[index].get_deadline();
    date_input.put(deadline.date);
    time_input.put(deadline.time);
}

void OverdueScreen::complete()
{
    const int id = task_list.selected_record();
    if (id <= 0)
    {
        show_message("Выберите задачу в списке");
        return;
    }

    if (!complete_overdue(data, id, main_screen.get_data_filename()))
    {
        show_message("Не удалось отметить задачу");
        return;
    }

    fill_list();
    show_message("Задача выполнена");
}

void OverdueScreen::reschedule()
{
    const int id = task_list.selected_record();
    if (id <= 0)
    {
        show_message("Выберите задачу в списке");
        return;
    }

    if (!reschedule_overdue(data, id, date_input.get_string(), time_input.get_string(),
                            main_screen.get_data_filename()))
    {
        show_message("Проверьте дату (ДД.ММ.ГГГГ) и время (ЧЧ:ММ)");
        return;
    }

    fill_list();
    show_message("Срок перенесён");
}

void OverdueScreen::show_message(const std::string& message)
{
    message_output.put(message);
    message_output.show();
}
