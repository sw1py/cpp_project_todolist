#include "stats_screen.h"
#include "design.h"
#include "main_screen.h"

StatsScreen::StatsScreen(Graph_lib::Window& window, MainScreen& main, const AppData& app_data)
    : window_ref(window), data(app_data),
      high_separator {LSStyle::header_left, LSStyle::header_right},
      back_button {LSStyle::back_position, LSStyle::back_width, LSStyle::back_height,
                   "Back", &main, this},
      heading {LSStyle::date_position, "Статистика"},
      total_text {SSStyle::total_position, ""},
      done_text {SSStyle::done_position, ""},
      missed_text_line {SSStyle::missed_position, ""},
      by_category_title {SSStyle::by_category_position, "По категориям:"},
      category_list {{SSStyle::margin, SSStyle::list_y}, SSStyle::list_w, SSStyle::list_h}
{
    set_line_style(high_separator, Style::separator_pixel_count, Graph_lib::Line_style::solid);
    heading.set_font_size(20);
    missed_text_line.set_font_size(18);

    window_ref.attach(back_button);
    window_ref.attach(category_list);
    back_button.hide();
    category_list.hide();
}

std::string StatsScreen::missed_text(const TaskStats& stats)
{
    if (!stats.has_data())
        return "нет данных";

    // Округляем до целого процента.
    const int percent = static_cast<int>(stats.missed_percent() + 0.5);
    return "сроки нарушены в " + std::to_string(percent) + "%";
}

void StatsScreen::attach_to()
{
    const Deadline now = current_moment();
    const TaskStats stats = compute_task_stats(data.tasks, now);

    total_text.set_label("Всего задач: " + std::to_string(stats.total) +
                         ", без срока: " + std::to_string(stats.no_deadline));
    done_text.set_label("Выполнено: " + std::to_string(stats.done) +
                        ", в срок: " + std::to_string(stats.done_on_time) +
                        ", с опозданием: " + std::to_string(stats.done_late) +
                        ", просрочено сейчас: " + std::to_string(stats.overdue_open));
    missed_text_line.set_label("Итого: " + missed_text(stats));

    category_list.clear();
    const std::map<std::string, TaskStats> by_category = stats_by_category(data.tasks, now);
    for (const auto& item : by_category)
    {
        std::string name = item.first;
        if (name.empty())
            name = "Без категории";
        category_list.add_line(name + ": " + missed_text(item.second) +
                               " (задач: " + std::to_string(item.second.total) + ")");
    }
    if (by_category.empty())
        category_list.add_line("Нет данных");

    window_ref.attach(high_separator);
    window_ref.attach(heading);
    window_ref.attach(total_text);
    window_ref.attach(done_text);
    window_ref.attach(missed_text_line);
    window_ref.attach(by_category_title);
    back_button.show();
    category_list.show();
}

void StatsScreen::detach_from()
{
    window_ref.detach(high_separator);
    window_ref.detach(heading);
    window_ref.detach(total_text);
    window_ref.detach(done_text);
    window_ref.detach(missed_text_line);
    window_ref.detach(by_category_title);
    back_button.hide();
    category_list.hide();
}

void StatsScreen::refresh()
{
    detach_from();
    attach_to();
}
