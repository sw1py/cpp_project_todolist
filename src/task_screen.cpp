#include "task_screen.h"
#include "design.h"
#include "main_screen.h"

TaskScreen::TaskScreen(Graph_lib::Window& window, Screen& list, MainScreen& main, AppData& app_data)
    : window_ref(window), list_screen(list), main_screen(main), data(app_data),
      high_separator {LSStyle::header_left, LSStyle::header_right},
      back_button {LSStyle::back_position, LSStyle::back_width, LSStyle::back_height,
                   "Back", &list, this},
      save_button {{w_size - TSStyle::margin - TSStyle::save_width, TSStyle::save_y},
                   TSStyle::save_width, 34, "Сохранить", save_callback},
      heading {LSStyle::date_position, ""},
      title_label {{TSStyle::margin, 90}, "Название"},
      description_label {{TSStyle::margin, 155}, "Текст"},
      date_label {{TSStyle::margin, 413}, "Дата дедлайна"},
      time_label {{TSStyle::time_x, 413}, "Время (ЧЧ:ММ)"},
      title_input {{TSStyle::margin, 103}, TSStyle::field_width, TSStyle::field_height, ""},
      description_input {{TSStyle::margin, 168}, TSStyle::field_width, TSStyle::description_height, "", true},
      date_output {{TSStyle::margin, 426}, 180, TSStyle::field_height, ""},
      time_input {{TSStyle::time_x, 426}, 130, TSStyle::field_height, ""},
      error_output {{TSStyle::margin, TSStyle::save_y}, TSStyle::field_width - TSStyle::save_width - 12, 34, ""},
      category_label {TSStyle::category_label, "Категория"},
      new_category_label {TSStyle::new_category_label, "Новая категория / имя"},
      category_choice {{TSStyle::margin, TSStyle::category_y}, TSStyle::category_w, TSStyle::field_height},
      important_check {{TSStyle::important_x, TSStyle::category_y}, TSStyle::important_w, TSStyle::field_height, "Важно"},
      new_category_input {{TSStyle::new_category_x, TSStyle::category_y}, TSStyle::new_category_w,
                          TSStyle::field_height, ""},
      add_category_button {{TSStyle::add_category_x, TSStyle::category_y}, TSStyle::add_category_w,
                           TSStyle::field_height, "+", add_category_callback},
      rename_category_button {{TSStyle::rename_category_x, TSStyle::category_y}, TSStyle::rename_category_w,
                              TSStyle::field_height, "Переим.", rename_category_callback},
      remove_category_button {{TSStyle::remove_category_x, TSStyle::category_y}, TSStyle::remove_category_w,
                              TSStyle::field_height, "Удал.", remove_category_callback}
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
    window_ref.attach(category_choice);
    window_ref.attach(important_check);
    window_ref.attach(new_category_input);
    window_ref.attach(add_category_button);
    window_ref.attach(rename_category_button);
    window_ref.attach(remove_category_button);
    save_button.set_callback_data(this);
    add_category_button.set_callback_data(this);
    rename_category_button.set_callback_data(this);
    remove_category_button.set_callback_data(this);

    back_button.hide();
    save_button.hide();
    title_input.hide();
    description_input.hide();
    date_output.hide();
    time_input.hide();
    error_output.hide();
    category_choice.hide();
    important_check.hide();
    new_category_input.hide();
    add_category_button.hide();
    rename_category_button.hide();
    remove_category_button.hide();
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
    fill_categories(entry ? entry->get_category() : "");
    important_check.set_checked(task ? task->is_important() : false);
    new_category_input.put("");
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
    window_ref.attach(category_label);
    window_ref.attach(new_category_label);
    category_choice.show();
    new_category_input.show();
    add_category_button.show();
    rename_category_button.show();
    remove_category_button.show();
    if (editing_task)
    {
        window_ref.attach(date_label);
        window_ref.attach(time_label);
        date_output.show();
        time_input.show();
        important_check.show(); // У заметок нет важности, только у задач.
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
    window_ref.detach(category_label);
    window_ref.detach(new_category_label);
    category_choice.hide();
    important_check.hide();
    new_category_input.hide();
    add_category_button.hide();
    rename_category_button.hide();
    remove_category_button.hide();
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

    // Первая строка списка — «Без категории», ей соответствует пустая категория.
    std::string category = "";
    if (category_choice.selected_index() > 0)
        category = category_choice.get_string();
    if (!changed.set_record_category(entry->get_id(), category))
    {
        show_error("Не удалось изменить категорию");
        return;
    }

    if (editing_task)
        static_cast<Task*>(entry)->set_important(important_check.is_checked());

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

void TaskScreen::add_category_callback(Graph_lib::Address, Graph_lib::Address owner)
{
    Graph_lib::reference_to<TaskScreen>(owner).add_category();
}

void TaskScreen::add_category()
{
    AppData changed = data;
    if (!changed.add_category(new_category_input.get_string()))
    {
        show_error("Пустое имя или такая категория уже есть");
        return;
    }

    // add_category кладёт новую категорию в конец списка (без лишних пробелов).
    const std::string new_category = changed.custom_categories.back();
    if (!main_screen.save_records(changed))
    {
        show_error("Не удалось сохранить todolist.json");
        return;
    }

    fill_categories(new_category);
    new_category_input.put("");
    error_output.hide();
}

void TaskScreen::rename_category_callback(Graph_lib::Address, Graph_lib::Address owner)
{
    Graph_lib::reference_to<TaskScreen>(owner).rename_category();
}

void TaskScreen::remove_category_callback(Graph_lib::Address, Graph_lib::Address owner)
{
    Graph_lib::reference_to<TaskScreen>(owner).remove_category();
}

void TaskScreen::rename_category()
{
    // Переименовываем категорию, выбранную в списке, в имя из поля «Новая категория / имя».
    const int index = category_choice.selected_index();
    AppData changed = data;
    if (index <= 0 || !changed.rename_category(category_choice.get_string(), new_category_input.get_string()))
    {
        show_error("Выберите свою категорию и введите новое имя");
        return;
    }

    if (!main_screen.save_records(changed))
    {
        show_error("Не удалось сохранить todolist.json");
        return;
    }

    // Порядок категорий не меняется, поэтому выбираем ту же строку.
    fill_categories("");
    category_choice.select(index);
    new_category_input.put("");
    error_output.hide();
}

void TaskScreen::remove_category()
{
    // Удалить можно только свою категорию. У записей с ней категория станет пустой.
    AppData changed = data;
    if (category_choice.selected_index() <= 0 || !changed.remove_category(category_choice.get_string()))
    {
        show_error("Удалить можно только свою категорию");
        return;
    }

    if (!main_screen.save_records(changed))
    {
        show_error("Не удалось сохранить todolist.json");
        return;
    }

    fill_categories("");
    error_output.hide();
}

void TaskScreen::fill_categories(const std::string& selected)
{
    category_choice.clear();
    category_choice.add_line("Без категории");
    category_choice.select(0);

    const std::vector<std::string> categories = data.all_categories();
    for (std::size_t i = 0; i < categories.size(); ++i)
    {
        category_choice.add_line(categories[i]);
        if (categories[i] == selected)
            category_choice.select(static_cast<int>(i) + 1);
    }
}
