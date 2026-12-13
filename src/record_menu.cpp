#include "record_menu.h"
#include "design.h"
#include "main_screen.h"

RecordMenu::RecordMenu(Graph_lib::Window& window, MainScreen& main, AppData& app_data)
    : window_ref(window), main_screen(main), data(app_data),
      high_separator {LSStyle::header_left, LSStyle::header_right},
      back_button {LSStyle::back_position, LSStyle::back_width, LSStyle::back_height,
                   "Back", &main, this},
      heading {LSStyle::date_position, ""},
      title_text {RMStyle::title_position, ""},
      info_text {RMStyle::info_position, ""},
      status_text {RMStyle::status_position, ""},
      read_button {{RMStyle::margin, RMStyle::first_button_y}, RMStyle::button_w, RMStyle::button_h,
                   "Прочитать", read_callback},
      delete_button {{RMStyle::margin, RMStyle::first_button_y + RMStyle::button_step},
                     RMStyle::button_w, RMStyle::button_h, "Удалить", delete_callback},
      done_button {{RMStyle::margin, RMStyle::first_button_y + 2 * RMStyle::button_step},
                   RMStyle::button_w, RMStyle::button_h, "Отметить сделанной", done_callback},
      error_output {{RMStyle::margin, RMStyle::error_y}, TSStyle::field_width, 34, ""}
{
    set_line_style(high_separator, Style::separator_pixel_count, Graph_lib::Line_style::solid);
    heading.set_font_size(20);
    title_text.set_font_size(18);

    window_ref.attach(back_button);
    window_ref.attach(read_button);
    window_ref.attach(delete_button);
    window_ref.attach(done_button);
    window_ref.attach(error_output);
    read_button.set_callback_data(this);
    delete_button.set_callback_data(this);
    done_button.set_callback_data(this);

    back_button.hide();
    read_button.hide();
    delete_button.hide();
    done_button.hide();
    error_output.hide();
}

bool RecordMenu::prepare(int id, bool task, Screen* from)
{
    const int index = data.record_index(id, task);
    if (index < 0 || !from)
        return false;

    record_id = id;
    is_task = task;
    last_screen = from;
    back_button.set_last_screen(from);

    if (is_task)
    {
        const Task& record = data.tasks[index];
        heading.set_label("Задача · " + record.get_created_date());
        title_text.set_label(record.get_title());

        const Deadline& deadline = record.get_deadline();
        if (deadline.date.empty())
            info_text.set_label("Срок не задан");
        else
            info_text.set_label("Срок: " + deadline.date + " " + deadline.time);

        std::string status = record.is_done() ? "Выполнена" : "Не выполнена";
        if (record.is_important())
            status += ", важная";
        status_text.set_label(status);
    }
    else
    {
        const Note& record = data.notes[index];
        heading.set_label("Заметка · " + record.get_created_date());
        title_text.set_label(record.get_title());
        info_text.set_label("");
        status_text.set_label("");
    }

    error_output.put("");
    return true;
}

void RecordMenu::attach_to()
{
    window_ref.attach(high_separator);
    window_ref.attach(heading);
    window_ref.attach(title_text);
    window_ref.attach(info_text);
    window_ref.attach(status_text);
    back_button.show();
    read_button.show();
    delete_button.show();

    // Кнопку «Отметить сделанной» показываем только для невыполненной задачи.
    const int index = data.record_index(record_id, true);
    if (is_task && index >= 0 && !data.tasks[index].is_done())
        done_button.show();
}

void RecordMenu::detach_from()
{
    window_ref.detach(high_separator);
    window_ref.detach(heading);
    window_ref.detach(title_text);
    window_ref.detach(info_text);
    window_ref.detach(status_text);
    back_button.hide();
    read_button.hide();
    delete_button.hide();
    done_button.hide();
    error_output.hide();
}

void RecordMenu::refresh()
{
    detach_from();
    attach_to();
}

void RecordMenu::read_callback(Graph_lib::Address, Graph_lib::Address owner)
{
    Graph_lib::reference_to<RecordMenu>(owner).read();
}

void RecordMenu::delete_callback(Graph_lib::Address, Graph_lib::Address owner)
{
    Graph_lib::reference_to<RecordMenu>(owner).remove();
}

void RecordMenu::done_callback(Graph_lib::Address, Graph_lib::Address owner)
{
    Graph_lib::reference_to<RecordMenu>(owner).mark_done();
}

void RecordMenu::read()
{
    // Карточка записи открывается из списка дня, в котором запись создана.
    const int index = data.record_index(record_id, is_task);
    if (index < 0)
    {
        show_error("Запись не найдена");
        return;
    }

    std::string created_date;
    if (is_task)
        created_date = data.tasks[index].get_created_date();
    else
        created_date = data.notes[index].get_created_date();

    new_Date date;
    if (!date_from_string(created_date, date))
    {
        show_error("Неверная дата записи");
        return;
    }

    ListScreen& list = main_screen.get_list_screen_ref();
    list.set_date(date);
    detach_from();
    if (!list.open_card(is_task, index))
        attach_to();
}

void RecordMenu::remove()
{
    AppData changed = data;
    if (!changed.remove_record(record_id))
    {
        show_error("Не удалось удалить запись");
        return;
    }

    if (!main_screen.save_records(changed))
    {
        show_error("Не удалось сохранить todolist.json");
        return;
    }

    go_back();
}

void RecordMenu::mark_done()
{
    AppData changed = data;
    if (!changed.complete_task(record_id))
    {
        show_error("Не удалось отметить задачу");
        return;
    }

    if (!main_screen.save_records(changed))
    {
        show_error("Не удалось сохранить todolist.json");
        return;
    }

    go_back();
}

void RecordMenu::go_back()
{
    detach_from();
    last_screen->attach_to();
}

void RecordMenu::show_error(const std::string& message)
{
    error_output.put(message);
    error_output.show();
}
