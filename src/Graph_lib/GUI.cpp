#include <sstream>
#include <string>
#include <FL/Fl_Browser.H>

#include "GUI.h"

using namespace Graph_lib;

void Widget::set_callback_data(Address data) { pw->user_data(data); }

void Button::attach(Window& win)
{
  pw = new Fl_Button{loc.x, loc.y, width, height};
  pw->copy_label(label.c_str());
  pw->callback(reinterpret_cast<Fl_Callback*>(do_it), this);  // pass this widget
  own = &win;
}

int In_box::get_int()
{
  Fl_Input& pi = reference_to<Fl_Input>(pw);
  const char* p = pi.value();
  if (!isdigit(p[0]))
    return -999999;
  return atoi(p);
}

std::string In_box::get_string()
{
  Fl_Input& pi = reference_to<Fl_Input>(pw);
  return std::string(pi.value());
}

void In_box::put(const std::string& text) { reference_to<Fl_Input>(pw).value(text.c_str()); }

void In_box::attach(Window& win)
{
  auto* input = new Fl_Input{loc.x, loc.y, width, height, label.c_str()};
  if (multiline)
  {
    input->type(FL_MULTILINE_INPUT);
    input->wrap(1);
  }
  pw = input;
  own = &win;
}

void Out_box::put(int i)
{
  Fl_Output& po = reference_to<Fl_Output>(pw);
  std::stringstream ss;
  ss << i;
  po.value(ss.str().c_str());
}

void Out_box::put(const std::string& s) { reference_to<Fl_Output>(pw).value(s.c_str()); }

void Out_box::attach(Window& win)
{
  pw = new Fl_Output{loc.x, loc.y, width, height, label.c_str()};
  own = &win;
}

void List_box::attach(Window& win)
{
  auto* browser = new Fl_Browser{loc.x, loc.y, width, height};
  browser->format_char(0);
  browser->column_char(0);
  if (do_it)
  {
    browser->type(FL_HOLD_BROWSER);
    browser->when(FL_WHEN_RELEASE_ALWAYS);
    browser->callback(reinterpret_cast<Fl_Callback*>(do_it), this);
  }
  pw = browser;
  own = &win;
}

void List_box::add_line(const std::string& text, int record_number)
{
  record_numbers.push_back(record_number);
  reference_to<Fl_Browser>(pw).add(text.c_str());
}

int List_box::selected_record()
{
  const int row = reference_to<Fl_Browser>(pw).value();
  if (row <= 0 || static_cast<std::size_t>(row) > record_numbers.size())
    return 0;

  return record_numbers[row - 1];
}

void List_box::clear()
{
  reference_to<Fl_Browser>(pw).clear();
  record_numbers.clear();
}

int Menu::attach(Button& b)
{
  b.width = width;
  b.height = height;

  switch (k)
  {
  case horizontal:
    b.loc = Point{loc.x + offset, loc.y};
    offset += b.width;
    break;
  case vertical:
    b.loc = Point{loc.x, loc.y + offset};
    offset += b.height;
    break;
  }
  selection.push_back(&b);
  return int(selection.size() - 1);
}

int Menu::attach(Button* p)
{
  //  owned.push_back(p);
  return attach(*p);
}
