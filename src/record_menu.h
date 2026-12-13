#ifndef RECORD_MENU
#define RECORD_MENU

#include "screen.h"
#include "back_button.h"
#include "backend/storage.h"

class MainScreen;

// Меню записи: «Прочитать», «Удалить», «Отметить сделанной» (только для задач).
// Открывается по клику на запись в списке и по клику на кнопку дедлайна.
class RecordMenu : public Screen
{
public:
    RecordMenu(Graph_lib::Window& window, MainScreen& main_screen, AppData& data);

    // Запоминает запись и экран, на который нужно вернуться. false, если записи нет.
    bool prepare(int id, bool is_task, Screen* from);

    void attach_to() override;
    void detach_from() override;
    void refresh() override;

private:
    static void read_callback(Graph_lib::Address, Graph_lib::Address owner);
    static void delete_callback(Graph_lib::Address, Graph_lib::Address owner);
    static void done_callback(Graph_lib::Address, Graph_lib::Address owner);
    void read();
    void remove();
    void mark_done();
    void go_back();
    void show_error(const std::string& message);

    Graph_lib::Window& window_ref;
    MainScreen& main_screen;
    AppData& data;
    Screen* last_screen = nullptr;
    int record_id = 0;
    bool is_task = true;

    Graph_lib::Line high_separator;
    BackButton back_button;
    Graph_lib::Text heading;
    Graph_lib::Text title_text;
    Graph_lib::Text info_text;
    Graph_lib::Text status_text;
    Graph_lib::Button read_button;
    Graph_lib::Button delete_button;
    Graph_lib::Button done_button;
    Graph_lib::Out_box error_output;
};

#endif
