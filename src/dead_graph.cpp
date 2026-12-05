#include "dead_graph.h"

namespace
{
    constexpr int deadline_top = 162;
    constexpr int row_height = 57;
}

DeadlButton::DeadlButton(Graph_lib::Point position, const std::function<void(int)>& open_entry)
    : ActionButton(position, Style::sidebar_width, row_height - 6, "",
                   [this, open_entry] { open_entry(id); })
{
}

void DeadlButton::show_task(const Task& task)
{
    id = task.get_id();
    const std::string title = task.get_title();
    const Deadline& deadline = task.get_deadline();
    set_text("  " + title + "\n  " + deadline.date + "  " + deadline.time);
    set_tooltip(title);
}

void RightPanel::attach(Graph_lib::Window& window, const std::function<void(int)>& open_entry)
{
    const int x = Style::sidebar_x;
    const int width = Style::sidebar_width;
    date_text = &Graph_lib::label(x, 24, width, 30, "", 16, Graph_lib::Font::helvetica_bold);
    task_count_text = &Graph_lib::label(x, 61, width, 25, "");
    Graph_lib::label(x, 123, width, 29, "Ближайшие дедлайны", 16, Graph_lib::Font::helvetica_bold);
    empty_text = &Graph_lib::label(x, deadline_top, width, 32, "Нет ближайших дедлайнов");
    for (int row = 0; row < limit; ++row)
    {
        auto* button = new DeadlButton{{x, deadline_top + row * row_height}, open_entry};
        buttons.push_back(button);
        button->attach(window);
        button->align_text_left();
    }
}

void RightPanel::refresh(std::size_t task_count, const std::string& today, const std::vector<Task>& upcoming)
{
    date_text->set_text(today);
    task_count_text->set_text("Задач всего: " + std::to_string(task_count));
    empty_text->set_visible(upcoming.empty());

    for (int row = 0; row < buttons.size(); ++row)
    {
        if (row < static_cast<int>(upcoming.size()))
        {
            buttons[row].show_task(upcoming[row]);
            buttons[row].show();
        }
        else
        {
            buttons[row].hide();
        }
    }
}
