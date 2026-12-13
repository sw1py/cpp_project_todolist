#ifndef OVERDUE_SCREEN
#define OVERDUE_SCREEN

#include "screen.h"
#include "back_button.h"
#include "backend/storage.h"

class MainScreen;

// Экран со списком просроченных задач.
// Выбираем задачу в списке и жмём «Выполнено» или «Перенести».
class OverdueScreen : public Screen
{
public:
    OverdueScreen(Graph_lib::Window& window, MainScreen& main_screen, AppData& data);

    void attach_to() override;
    void detach_from() override;
    void refresh() override;

private:
    static void task_selected(Graph_lib::Address, Graph_lib::Address owner);
    static void done_callback(Graph_lib::Address, Graph_lib::Address owner);
    static void reschedule_callback(Graph_lib::Address, Graph_lib::Address owner);
    void fill_list();
    void put_selected_deadline();
    void complete();
    void reschedule();
    void show_message(const std::string& message);

    Graph_lib::Window& window_ref;
    MainScreen& main_screen;
    AppData& data;

    Graph_lib::Line high_separator;
    BackButton back_button;
    Graph_lib::Text heading;
    Graph_lib::List_box task_list;
    Graph_lib::Text date_label;
    Graph_lib::Text time_label;
    Graph_lib::In_box date_input;
    Graph_lib::In_box time_input;
    Graph_lib::Button done_button;
    Graph_lib::Button reschedule_button;
    Graph_lib::Out_box message_output;
};

#endif
