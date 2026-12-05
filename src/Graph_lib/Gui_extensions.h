#ifndef GRAPH_LIB_GUI_EXTENSIONS_H
#define GRAPH_LIB_GUI_EXTENSIONS_H

#include "GUI.h"
#include <FL/Fl_Box.H>
#include <FL/Fl_Group.H>
#include <FL/Fl_Hold_Browser.H>
#include <functional>
#include <initializer_list>
#include <vector>

// Дополнения к учебной Graph_lib для интерфейса ToDoList.
namespace Graph_lib
{
    // Окно и группы виджетов.
    void prepare_fixed_window(Window& window);
    void show_window(Window& window);
    void redraw_window(Window& window);
    void begin_layout(Window& window);
    void end_layout(Window& window);

    class WidgetGroup : public Fl_Group
    {
    public:
        WidgetGroup(int width, int height);
        void finish_layout();
        void set_visible(bool visible);
    };

    // Подписи и оформление виджетов.
    Color rgb(int red, int green, int blue);
    Color background_color();
    Color divider_color();

    class Label : public Fl_Box
    {
    public:
        Label(int x, int y, int width, int height, const char* text, int size, Font font);

        void set_text(const std::string& text);
        void center_text();
        void set_text_color(Color color);
        void set_fill(Color color);
        void set_visible(bool visible);
    };

    Label& label(int x, int y, int width, int height, const char* text,
                 int size = 14, Font font = Font::helvetica);

    // Кнопка Graph_lib с обработчиком, который может обращаться к экрану.
    class ActionButton : public Button
    {
    public:
        ActionButton(Point position, int width, int height, const std::string& text,
                     std::function<void()> action);

        void attach(Window& window) override;
        void set_text(const std::string& text);
        void set_background(Color color);
        void set_text_style(bool bold, bool muted);
        void align_text_left();
        void set_tooltip(const std::string& text);

    private:
        Fl_Button& widget();
        std::function<void()> action;
    };

    enum class InputMode { single_line, multiline };

    class TextField : public Fl_Input
    {
    public:
        TextField(int x, int y, int width, int height, InputMode mode = InputMode::single_line);

        std::string text() const;
        void set_text(const std::string& text);
        void set_width(int width);
        void set_visible(bool visible);
        void focus();
    };

    // Обработчик получает ID записи, сохранённый вместе со строкой списка.
    class ItemList : public Fl_Hold_Browser
    {
    public:
        ItemList(int x, int y, int width, int height, std::function<void(int)> on_select);

        void add_item(int id, const std::string& text);
        void clear_items();

    private:
        std::vector<int> ids;
        std::function<void(int)> on_select;

        void select_item();
    };

    // Возвращает номер пункта с нуля или -1 при отмене.
    int popup_menu(std::initializer_list<const char*> items);
    void show_alert(const std::string& message);
}

#endif
