#ifndef STATS_SCREEN
#define STATS_SCREEN

#include "screen.h"
#include "back_button.h"
#include "backend/storage.h"

class MainScreen;

// Простой экран статистики по задачам.
class StatsScreen : public Screen
{
public:
    StatsScreen(Graph_lib::Window& window, MainScreen& main_screen, const AppData& data);

    void attach_to() override;
    void detach_from() override;
    void refresh() override;

private:
    // Текст вида «25%» или «нет данных», если задач со сроком нет.
    static std::string missed_text(const TaskStats& stats);

    Graph_lib::Window& window_ref;
    const AppData& data;

    Graph_lib::Line high_separator;
    BackButton back_button;
    Graph_lib::Text heading;
    Graph_lib::Text total_text;
    Graph_lib::Text done_text;
    Graph_lib::Text missed_text_line;
    Graph_lib::Text by_category_title;
    Graph_lib::List_box category_list;
};

#endif
