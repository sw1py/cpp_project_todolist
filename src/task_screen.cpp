#include "task_screen.h"
#include "design.h"
#include "main_screen.h"

TaskScreen::TaskScreen(Graph_lib::Window& window, Screen& list, MainScreen& main, AppData& app_data)
    : window_ref(window), list_screen(list), main_screen(main), data(app_data),
      high_separator {LSStyle::header_left, LSStyle::header_right},
      back_button {LSStyle::back_position, LSStyle::back_width, LSStyle::back_height,
                   "Back", BackButton::back_but_callback, &list, this},
      save_button {{w_size - TSStyle::margin - TSStyle::save_width, TSStyle::save_y},
                   TSStyle::save_width, 34, "Сохранить", save_callback},
      heading {LSStyle::date_position, ""},
      title_label {{TSStyle::margin, 90}, "Название"},
      description_label {{TSStyle::margin, 155}, "Текст"},
      date_label {{TSStyle::margin, 413}, "Дата дедлайна"},
      time_label {{TSStyle::time_x, 413}, "Время (ЧЧ:ММ)"},
      title_input {{TSStyle::margin, 103}, TSStyle::field_width, TSStyle::field_height, ""},
      description_input {{TSStyle::margin, 168}, TSStyle::field_width, 220, "", true},
      date_output {{TSStyle::margin, 426}, 180, TSStyle::field_height, ""},
      time_input {{TSStyle::time_x, 426}, 130, TSStyle::field_height, ""},
      error_output {{TSStyle::margin, TSStyle::save_y}, TSStyle::field_width - TSStyle::save_width - 12, 34, ""}
{
    set_line_style(high_separator, Style::separator_pixel_count, Graph_lib::Line_style::solid);
    heading.set_font_size(20);

    window_ref.attach(back_button);
    window_ref.attach(save_button);
    window_ref.attach(title_input);
    window_ref.attach(description_input);
    window_ref.attach(date_output);
    window_ref.attach(time_input);
    window_ref.attach(error_output);
    save_button.set_callback_data(this);

    back_button.hide();
    save_button.hide();
    title_input.hide();
    description_input.hide();
    date_output.hide();
    time_input.hide();
    error_output.hide();
}

bool TaskScreen::prepare(const new_Date& date, bool is_task, int index)
{
    if (!is_valid(date))
        return false;

    selected_date = date;
    editing_task = is_task;
    entry_index = index;
    const Note* entry = find_entry(data);
    if (index >= 0 && !entry)
        return false;

    const std::string day = date_to_string(date);
    heading.set_label(std::string(is_task ? "Задача · " : "Заметка · ") + day);
    title_input.put(entry ? entry->get_title() : "");
    description_input.put(entry ? entry->get_description() : "");

    date_output.put(day);
    const Task* task = entry && is_task ? static_cast<const Task*>(entry) : nullptr;
    time_input.put(task ? task->get_deadline().time : "");
    error_output.put("");
    error_output.hide();
    return true;
}

void TaskScreen::attach_to()
{
    window_ref.attach(high_separator);
    window_ref.attach(heading);
    window_ref.attach(title_label);
    window_ref.attach(description_label);
    back_button.show();
    save_button.show();
    title_input.show();
    description_input.show();
    if (editing_task)
    {
        window_ref.attach(date_label);
        window_ref.attach(time_label);
        date_output.show();
        time_input.show();
    }
}

void TaskScreen::detach_from()
{
    window_ref.detach(high_separator);
    window_ref.detach(heading);
    window_ref.detach(title_label);
    window_ref.detach(description_label);
    window_ref.detach(date_label);
    window_ref.detach(time_label);
    back_button.hide();
    save_button.hide();
    title_input.hide();
    description_input.hide();
    date_output.hide();
    time_input.hide();
    error_output.hide();
}

void TaskScreen::refresh()
{
    detach_from();
    attach_to();
}

void TaskScreen::save_callback(Graph_lib::Address, Graph_lib::Address owner)
{
    Graph_lib::reference_to<TaskScreen>(owner).save();
}

Note* TaskScreen::find_entry(AppData& source) const
{
    if (entry_index < 0)
        return nullptr;

    const std::size_t index = static_cast<std::size_t>(entry_index);
    if (editing_task)
        return index < source.tasks.size() ? &source.tasks[index] : nullptr;

    return index < source.notes.size() ? &source.notes[index] : nullptr;
}

void TaskScreen::save()
{
    const std::string title = title_input.get_string();
    const std::string description = description_input.get_string();
    if (!is_valid_title(title))
    {
        show_error("Введите название");
        return;
    }

    const std::string date = date_to_string(selected_date);
    Deadline deadline;
    if (editing_task)
    {
        deadline = {date, time_input.get_string()};
        if (deadline.time.empty())
        {
            show_error("Введите время дедлайна");
            return;
        }
        if (!is_valid_deadline(deadline))
        {
            show_error("Введите время в формате ЧЧ:ММ");
            return;
        }
    }

    AppData changed = data;
    Note* entry = nullptr;
    if (entry_index < 0)
    {
        if (editing_task)
        {
            if (add_task(changed.tasks, changed.next_id, title, description, date))
                entry = &changed.tasks.back();
        }
        else if (add_note(changed.notes, changed.next_id, title, description, date))
        {
            entry = &changed.notes.back();
        }
    }
    else
    {
        entry = find_entry(changed);
        if (entry && (!entry->set_title(title) || !entry->set_description(description)))
            entry = nullptr;
    }

    if (!entry || (editing_task && !static_cast<Task*>(entry)->set_deadline(deadline.date, deadline.time)))
    {
        show_error("Не удалось изменить запись");
        return;
    }

    if (!main_screen.save_records(changed))
    {
        show_error("Не удалось сохранить todolist.json");
        return;
    }

    detach_from();
    list_screen.attach_to();
}

void TaskScreen::show_error(const std::string& message)
{
    error_output.put(message);
    error_output.show();
}
