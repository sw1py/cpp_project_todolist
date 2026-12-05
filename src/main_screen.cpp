#include "main_screen.h"
#include "gui_storage.h"
#include <ctime>
#include <utility>

namespace
{
    constexpr int margin = Style::margin;
    constexpr int content_width = w_size - 2 * margin;
    constexpr int column_gap = 16;
    constexpr int list_width = (content_width - column_gap) / 2;
    constexpr int time_width = 170;
    constexpr int time_x = w_size - margin - time_width;
    constexpr int task_title_width = content_width - time_width - column_gap;

    std::tm local_time()
    {
        const std::time_t now = std::time(nullptr);
        const std::tm* local = std::localtime(&now);
        if (local)
        {
            return *local;
        }
        std::tm fallback{};
        fallback.tm_year = 100;
        fallback.tm_mday = 1;
        return fallback;
    }

    Note* find_note(std::vector<Note>& notes, int id)
    {
        for (Note& note : notes)
        {
            if (id > 0 && note.get_id() == id)
            {
                return &note;
            }
        }
        return nullptr;
    }
}

MainScreen::MainScreen(Graph_lib::Window& window, const std::string& filename)
    : window(window), filename(filename), data(load_gui_data(filename))
{
    const std::tm now = local_time();
    current_day = {now.tm_year + 1900, now.tm_mon + 1, now.tm_mday};
    shown_month = {current_day.year, current_day.month, 1};
    selected_day = current_day;

    Graph_lib::begin_layout(window);
    home = new Graph_lib::WidgetGroup{w_size, h_size};
    build_home();
    home->finish_layout();

    day_list = new Graph_lib::WidgetGroup{w_size, h_size};
    build_day_list();
    day_list->finish_layout();
    day_list->set_visible(false);

    editor = new Graph_lib::WidgetGroup{w_size, h_size};
    build_editor();
    editor->finish_layout();
    editor->set_visible(false);
    Graph_lib::end_layout(window);

    current_screen = home;
    show_home();
}

bool MainScreen::save_changes(AppData& changed)
{
    if (!changed.save(filename))
    {
        Graph_lib::show_alert("Не удалось сохранить изменения в файл:\n" + filename);
        return false;
    }

    data = std::move(changed);
    return true;
}

std::string MainScreen::display_date(const Note& note) const
{
    const std::string scheduled = note.get_scheduled_date();
    if (!scheduled.empty())
    {
        return scheduled;
    }

    const std::string date = note.get_created_date();
    return date.empty() ? date_to_string(current_day) : date;
}

std::string MainScreen::display_date(const Task& task) const
{
    const std::string& deadline = task.get_deadline().date;
    return deadline.empty() ? display_date(static_cast<const Note&>(task)) : deadline;
}

void MainScreen::add_button(int x, int y, int width, const char* text, std::function<void()> action)
{
    auto* button = new Graph_lib::ActionButton{{x, y}, width, 34, text, std::move(action)};
    buttons.push_back(button);
    button->attach(window);
}

void MainScreen::build_home()
{
    const int arrow_width = 38;
    const int right_arrow = margin + Style::calendar_width - arrow_width;
    add_button(margin, 24, arrow_width, "<", [this] { change_month(-1); });
    add_button(right_arrow, 24, arrow_width, ">", [this] { change_month(1); });

    month_title = &Graph_lib::label(margin + arrow_width, 24, Style::calendar_width - 2 * arrow_width,
                                    34, "", 18, Graph_lib::Font::helvetica_bold);
    month_title->center_text();
    month_grid.attach(window, [this](new_Date date) { open_day(date); });

    auto& deadline_mark = Graph_lib::label(margin, 469, 13, 13, "");
    deadline_mark.set_fill(Style::deadline);
    Graph_lib::label(margin + 20, 463, 200, 25, "Есть дедлайн");

    const int divider_x = (margin + Style::calendar_width + Style::sidebar_x) / 2;
    auto& divider = Graph_lib::label(divider_x, 24, 1, h_size - 48, "");
    divider.set_fill(Graph_lib::divider_color());
    right_panel.attach(window, [this](int id) { show_entry_menu(true, id); });
}

void MainScreen::build_day_list()
{
    add_button(margin, 24, 90, "Назад", [this] { show_home(); });
    day_title = &Graph_lib::label(130, 24, 390, 34, "", 18, Graph_lib::Font::helvetica_bold);
    task_list = &build_list(margin, true);
    note_list = &build_list(margin + list_width + column_gap, false);
}

Graph_lib::ItemList& MainScreen::build_list(int x, bool task)
{
    Graph_lib::label(x, 79, list_width, 29, task ? "Задачи" : "Заметки", 16, Graph_lib::Font::helvetica_bold);
    auto* list = new Graph_lib::ItemList{x, 114, list_width, 352,
                                       [this, task](int id) { show_entry_menu(task, id); }};

    add_button(x, 481, list_width, task ? "+ Добавить задачу" : "+ Добавить заметку",
               [this, task] { open_editor(task, 0); });
    return *list;
}

void MainScreen::build_editor()
{
    add_button(margin, 24, 90, "Назад", [this] { close_editor(); });
    editor_title = &Graph_lib::label(130, 24, 400, 34, "", 18, Graph_lib::Font::helvetica_bold);

    Graph_lib::label(margin, 78, 230, 25, "Название");
    title_input = new Graph_lib::TextField{margin, 109, task_title_width, 34};
    time_label = &Graph_lib::label(time_x, 78, time_width, 25, "Дедлайн (ЧЧ:ММ)");
    time_input = new Graph_lib::TextField{time_x, 109, time_width, 34};

    Graph_lib::label(margin, 159, 200, 25, "Описание");
    description_input = new Graph_lib::TextField{margin, 190, content_width, 278,
                                                 Graph_lib::InputMode::multiline};

    editor_error = &Graph_lib::label(margin, 481, content_width - 143, 34, "");
    editor_error->set_text_color(Graph_lib::Color::dark_red);
    add_button(w_size - margin - 124, 481, 124, "Сохранить", [this] { save_entry(); });
}

void MainScreen::show_screen(Graph_lib::WidgetGroup& screen)
{
    if (&screen != current_screen)
    {
        current_screen->set_visible(false);
        screen.set_visible(true);
        current_screen = &screen;
    }
    Graph_lib::redraw_window(window);
}

void MainScreen::show_home()
{
    refresh_home();
    show_screen(*home);
}

void MainScreen::refresh_home()
{
    const std::tm now = local_time();
    current_day = {now.tm_year + 1900, now.tm_mon + 1, now.tm_mday};
    const std::string today_text = date_to_string(current_day);
    char time_now[6]{};
    std::strftime(time_now, sizeof(time_now), "%H:%M", &now);

    const std::string title = std::string(month_name(shown_month.month)) + " " + std::to_string(shown_month.year);
    month_title->set_text(title);
    month_grid.refresh(shown_month, current_day, data.tasks);

    const auto upcoming = upcoming_tasks(data.tasks, RightPanel::limit, {today_text, time_now});
    right_panel.refresh(data.tasks.size(), today_text, upcoming);
    Graph_lib::redraw_window(window);
}

void MainScreen::change_month(int step)
{
    const new_Date next = add_months(shown_month, step);
    if (is_valid(next))
    {
        shown_month = next;
        refresh_home();
    }
}

void MainScreen::open_day(new_Date date)
{
    selected_day = date;
    refresh_day_list();
    show_screen(*day_list);
}

void MainScreen::refresh_day_list()
{
    const std::string day = date_to_string(selected_day);
    day_title->set_text(day);
    task_list->clear_items();
    note_list->clear_items();

    for (const Task& task : data.tasks)
    {
        if (display_date(task) == day)
        {
            std::string text = (task.is_done() ? "  ✓   " : "  □   ") + task.get_title();
            if (!task.get_deadline().time.empty())
            {
                text += "   " + task.get_deadline().time;
            }
            task_list->add_item(task.get_id(), text);
        }
    }
    for (const Note& note : data.notes)
    {
        if (display_date(note) == day)
        {
            note_list->add_item(note.get_id(), "  " + note.get_title());
        }
    }
}

void MainScreen::show_entry_menu(bool task, int id)
{
    const Task* current = task ? find_task_by_id(data.tasks, id) : nullptr;
    const Note* entry = task ? current : find_note(data.notes, id);
    if (!entry)
    {
        return;
    }

    enum MenuAction { open, remove, toggle_done };
    int choice;
    if (current)
    {
        const char* toggle_text = current->is_done() ? "Снять отметку" : "Отметить выполненной";
        choice = Graph_lib::popup_menu({"Открыть", "Удалить", toggle_text});
    }
    else
    {
        choice = Graph_lib::popup_menu({"Открыть", "Удалить"});
    }

    if (choice == open)
    {
        open_editor(task, id);
        return;
    }
    if (choice < 0)
    {
        return;
    }

    AppData changed = data;
    if (choice == remove)
    {
        const bool deleted = task ? remove_task(changed.tasks, id) : remove_note(changed.notes, id);
        if (!deleted)
        {
            return;
        }
    }
    else if (choice == toggle_done)
    {
        Task* item = find_task_by_id(changed.tasks, id);
        if (!item)
        {
            return;
        }
        if (item->is_done())
            item->mark_undone();
        else
            item->mark_done();
    }
    else
    {
        return;
    }

    if (save_changes(changed))
    {
        refresh_home();
        if (current_screen == day_list)
            refresh_day_list();
    }
}

void MainScreen::open_editor(bool task, int id)
{
    editing_id = id;
    editing_task = task;
    editor_return = current_screen;
    const Task* current_task = task ? find_task_by_id(data.tasks, id) : nullptr;
    const Note* entry = task ? current_task : find_note(data.notes, id);
    editing_date = date_to_string(selected_day);
    if (current_task)
        editing_date = display_date(*current_task);
    else if (entry)
        editing_date = display_date(*entry);
    const std::string heading = (task ? std::string("Задача") : "Заметка") + " · " + editing_date;
    editor_title->set_text(heading);
    title_input->set_width(task ? task_title_width : content_width);
    title_input->set_text(entry ? entry->get_title() : "");
    description_input->set_text(entry ? entry->get_description() : "");
    time_input->set_text(current_task ? current_task->get_deadline().time : "");
    editor_error->set_text("");
    time_label->set_visible(task);
    time_input->set_visible(task);
    show_screen(*editor);
    title_input->focus();
}

void MainScreen::close_editor()
{
    if (editor_return == day_list)
    {
        open_day(selected_day);
    }
    else
    {
        show_home();
    }
}

void MainScreen::save_entry()
{
    const std::string title = title_input->text();
    const std::string time = editing_task ? time_input->text() : "";
    if (!is_valid_title(title))
    {
        show_editor_error("Введите название", title_input);
        return;
    }
    const Deadline deadline{time.empty() ? "" : editing_date, time};
    if (!time.empty() && !is_valid_deadline(deadline))
    {
        show_editor_error("Введите время в формате ЧЧ:ММ", time_input);
        return;
    }

    const std::string description = description_input->text();
    // Сначала правим копию. Если запись на диск сорвётся, список останется прежним.
    AppData changed = data;
    bool updated = false;
    if (editing_id == 0)
    {
        const std::string created_date = date_to_string(today());
        if (editing_task)
        {
            if (add_task(changed.tasks, changed.next_id, title, description, created_date, editing_date))
            {
                updated = changed.tasks.back().set_deadline(deadline.date, deadline.time);
            }
        }
        else
        {
            updated = add_note(changed.notes, changed.next_id, title, description, created_date, editing_date);
        }
    }
    else
    {
        Task* task = editing_task ? find_task_by_id(changed.tasks, editing_id) : nullptr;
        Note* entry = editing_task ? task : find_note(changed.notes, editing_id);
        updated = entry && entry->set_title(title) && entry->set_description(description);
        if (updated && task)
        {
            updated = task->set_deadline(deadline.date, deadline.time);
        }
    }

    if (!updated)
    {
        show_editor_error("Не удалось изменить запись");
        return;
    }

    if (save_changes(changed))
        close_editor();
}

void MainScreen::show_editor_error(const char* message, Graph_lib::TextField* input)
{
    editor_error->set_text(message);
    if (input)
        input->focus();
}
