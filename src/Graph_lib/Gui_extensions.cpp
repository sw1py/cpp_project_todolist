#include "Gui_extensions.h"
#include <FL/Fl_Menu_Item.H>
#include <FL/fl_ask.H>
#include <utility>

namespace Graph_lib
{
    void prepare_fixed_window(Window& window)
    {
        // Конструктор Window уже показал окно. Ограничения задаём до повторного показа.
        window.hide();
        window.resizable(nullptr);
        window.size_range(window.x_max(), window.y_max(), window.x_max(), window.y_max());
    }

    void show_window(Window& window)
    {
        window.show();
    }

    void redraw_window(Window& window)
    {
        window.redraw();
    }

    void begin_layout(Window& window)
    {
        window.begin();
    }

    void end_layout(Window& window)
    {
        window.end();
    }

    WidgetGroup::WidgetGroup(int width, int height)
        : Fl_Group(0, 0, width, height)
    {
    }

    void WidgetGroup::finish_layout()
    {
        end();
    }

    void WidgetGroup::set_visible(bool visible)
    {
        if (visible)
            show();
        else
            hide();
    }

    Color rgb(int red, int green, int blue)
    {
        return Color(fl_rgb_color(red, green, blue));
    }

    Color background_color()
    {
        return Color(FL_BACKGROUND_COLOR);
    }

    Color divider_color()
    {
        return Color(FL_DARK2);
    }

    Label::Label(int x, int y, int width, int height, const char* text, int size, Font font)
        : Fl_Box(x, y, width, height)
    {
        copy_label(text);
        align(FL_ALIGN_INSIDE | FL_ALIGN_LEFT | FL_ALIGN_CLIP);
        labelsize(size);
        labelfont(static_cast<Fl_Font>(font.as_int()));
    }

    void Label::set_text(const std::string& text)
    {
        copy_label(text.c_str());
        redraw();
    }

    void Label::center_text()
    {
        align(FL_ALIGN_INSIDE | FL_ALIGN_CENTER | FL_ALIGN_CLIP);
    }

    void Label::set_text_color(Color text_color)
    {
        labelcolor(text_color.as_int());
    }

    void Label::set_fill(Color fill)
    {
        box(FL_FLAT_BOX);
        color(fill.as_int());
    }

    void Label::set_visible(bool visible)
    {
        if (visible)
            show();
        else
            hide();
    }

    Label& label(int x, int y, int width, int height, const char* text, int size, Font font)
    {
        return *new Label{x, y, width, height, text, size, font};
    }

    ActionButton::ActionButton(Point position, int width, int height, const std::string& text,
                               std::function<void()> action)
        : Button(position, width, height, text, nullptr), action(std::move(action))
    {
    }

    void ActionButton::attach(Window& window)
    {
        auto* button = new Fl_Button{loc.x, loc.y, width, height};
        pw = button;
        own = &window;
        button->copy_label(label.c_str());
        button->callback([](Fl_Widget*, void* data)
        {
            static_cast<ActionButton*>(data)->action();
        }, this);
    }

    void ActionButton::set_text(const std::string& text)
    {
        widget().copy_label(text.c_str());
        widget().redraw();
    }

    void ActionButton::set_background(Color background)
    {
        widget().color(background.as_int());
    }

    void ActionButton::set_text_style(bool bold, bool muted)
    {
        widget().labelfont(bold ? FL_HELVETICA_BOLD : FL_HELVETICA);
        widget().labelcolor(muted ? FL_DARK3 : FL_FOREGROUND_COLOR);
    }

    void ActionButton::align_text_left()
    {
        widget().align(FL_ALIGN_INSIDE | FL_ALIGN_LEFT | FL_ALIGN_CLIP);
    }

    void ActionButton::set_tooltip(const std::string& text)
    {
        widget().copy_tooltip(text.c_str());
    }

    Fl_Button& ActionButton::widget()
    {
        return *static_cast<Fl_Button*>(pw);
    }

    TextField::TextField(int x, int y, int width, int height, InputMode mode)
        : Fl_Input(x, y, width, height)
    {
        if (mode == InputMode::multiline)
        {
            type(FL_MULTILINE_INPUT);
            wrap(1);
        }
    }

    std::string TextField::text() const
    {
        return value();
    }

    void TextField::set_text(const std::string& text)
    {
        value(text.c_str());
    }

    void TextField::set_width(int width)
    {
        resize(x(), y(), width, h());
    }

    void TextField::set_visible(bool visible)
    {
        if (visible)
            show();
        else
            hide();
    }

    void TextField::focus()
    {
        take_focus();
    }

    ItemList::ItemList(int x, int y, int width, int height, std::function<void(int)> on_select)
        : Fl_Hold_Browser(x, y, width, height), on_select(std::move(on_select))
    {
        format_char(0);
        column_char(0);
        when(FL_WHEN_RELEASE);
        callback([](Fl_Widget*, void* owner)
        {
            static_cast<ItemList*>(owner)->select_item();
        }, this);
    }

    void ItemList::add_item(int id, const std::string& text)
    {
        ids.push_back(id);
        add(text.c_str());
    }

    void ItemList::clear_items()
    {
        clear();
        ids.clear();
    }

    void ItemList::select_item()
    {
        const int row = value();
        if (row > 0 && row <= static_cast<int>(ids.size()))
        {
            const int id = ids[row - 1];
            deselect(0);
            on_select(id);
        }
    }

    int popup_menu(std::initializer_list<const char*> items)
    {
        if (items.size() == 0)
        {
            return -1;
        }

        // Последний пустой пункт отмечает конец списка.
        std::vector<Fl_Menu_Item> menu(items.size() + 1);
        std::size_t index = 0;
        for (const char* item : items)
        {
            menu[index++].text = item;
        }
        const Fl_Menu_Item* selected = menu.front().popup(Fl::event_x(), Fl::event_y());
        return selected ? static_cast<int>(selected - menu.data()) : -1;
    }

    void show_alert(const std::string& message)
    {
        fl_alert("%s", message.c_str());
    }
}
