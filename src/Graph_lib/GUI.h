//
// This is a GUI support code to the chapters 12-16 of the book
// "Programming -- Principles and Practice Using C++" by Bjarne Stroustrup
//
#ifndef GUI_GUARD
#define GUI_GUARD

#include "Graph.h"
#include "Window.h"

namespace Graph_lib {

//------------------------------------------------------------------------------

using Address = void*;                        // Address is a synonym for void*
using Callback = void (*)(Address, Address);  // FLTK's required function type for all callbacks

//------------------------------------------------------------------------------

template <class W> W& reference_to (Address pw)
// treat an address as a reference to a W
{
  return *static_cast<W*>(pw);
}

//------------------------------------------------------------------------------

class Widget
{
  // Widget is a handle to an Fl_widget - it is *not* an Fl_widget
  // We try to keep our interface classes at arm's length from FLTK

public:
  Widget(Point xy, int w, int h, const std::string& s, Callback cb) : loc{xy}, width{w}, height{h}, label{s}, do_it{cb}
  {}
  //My kind of constructor for widjet without label
  Widget(Point xy, int w, int h, Callback cb) : loc(xy), width(w), height(h), label(""), do_it(cb)
  {}

  virtual void move (int dx, int dy)
  {
    hide();
    pw->position(loc.x += dx, loc.y += dy);
    show();
  }
  //My function for safefull delete widjet in himself callback
  void schedule_deletion() {
    Fl::delete_widget(pw);
    pw = nullptr;
  }

  virtual void hide () { pw->hide(); }

  virtual void show () { pw->show(); }

  virtual void attach (Window&) = 0;

  void set_callback_data (Address data);

  Window& window () { return *own; }

  Point loc;
  int width;
  int height;
  std::string label;
  Callback do_it;

  virtual ~Widget() {}

  Widget& operator= (const Widget&) = delete;  // don't copy Widgets
  Widget(const Widget&) = delete;


protected:
  Window* own;    // every Widget belongs to a Window
  Fl_Widget* pw;  // connection to the FLTK Widget
};

//------------------------------------------------------------------------------

struct Button : Widget
{
  Button(Point xy, int w, int h, const std::string& label, Callback cb) : Widget{xy, w, h, label, cb} {}
  //My kind for constructor for button without label
  Button(Point xy, int w, int h, Callback cb) : Widget{xy, w, h, cb} {}
  void attach (Window&);
};

//------------------------------------------------------------------------------

struct In_box : Widget
{
  In_box(Point xy, int w, int h, const std::string& s, bool multiline = false)
      : Widget{xy, w, h, s, nullptr}, multiline{multiline} {}

  int get_int ();
  std::string get_string ();
  void put (const std::string& text);

  void attach (Window& win);

private:
  bool multiline;
};

//------------------------------------------------------------------------------

struct Out_box : Widget
{
  Out_box(Point xy, int w, int h, const std::string& s) : Widget{xy, w, h, s, nullptr} {}

  void put (int);
  void put (const std::string&);

  void attach (Window& win);
};

//------------------------------------------------------------------------------

struct List_box : Widget
{
  List_box(Point xy, int w, int h, Callback cb = nullptr) : Widget{xy, w, h, cb} {}

  void attach (Window& win) override;
  void add_line (const std::string& text, int record_number = 0);
  int selected_record ();
  void clear ();

private:
  std::vector<int> record_numbers;
};

//------------------------------------------------------------------------------

// Выпадающий список (Fl_Choice). Строки храним у себя, чтобы вернуть текст как есть.
struct Choice_box : Widget
{
  Choice_box(Point xy, int w, int h) : Widget{xy, w, h, nullptr} {}

  void attach (Window& win) override;
  void add_line (const std::string& text);
  void select (int index);
  int selected_index ();          // -1, если ничего не выбрано
  std::string get_string ();      // текст выбранной строки
  void clear ();

private:
  std::vector<std::string> lines;
};

//------------------------------------------------------------------------------

// Флажок (Fl_Check_Button) с подписью справа.
struct Check_box : Widget
{
  Check_box(Point xy, int w, int h, const std::string& label, Callback cb = nullptr)
      : Widget{xy, w, h, label, cb} {}

  void attach (Window& win) override;
  bool is_checked ();
  void set_checked (bool value);
};

//------------------------------------------------------------------------------

struct Menu : Widget
{
  enum Kind
  {
    horizontal,
    vertical
  };

  Menu(Point xy, int w, int h, Kind kk, const std::string& label) : Widget{xy, w, h, label, nullptr}, k{kk}, offset{0}
  {
  }

  Vector_ref<Button> selection;
  Kind k;
  int offset;

  int attach (Button& b);  // Menu does not delete &b
  int attach (Button* p);  // Menu deletes p

  void show ()  // show all buttons
  {
    for (int i = 0; i < selection.size(); ++i)
      selection[i].show();
  }

  void hide ()  // hide all buttons
  {
    for (int i = 0; i < selection.size(); ++i)
      selection[i].hide();
  }

  void move (int dx, int dy)  // move all buttons
  {
    for (int i = 0; i < selection.size(); ++i)
      selection[i].move(dx, dy);
  }

  void attach (Window& win)  // attach all buttons
  {
    for (int i = 0; i < selection.size(); ++i)
      win.attach(selection[i]);
    own = &win;
  }
};

//------------------------------------------------------------------------------

}  // namespace Graph_lib

#endif  // GUI_GUARD
