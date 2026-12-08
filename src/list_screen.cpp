#include "list_screen.h"
#include "design.h"
#include "main_screen.h"

Graph_lib::Point h {100, 100};
Graph_lib::Point j {400, 400};

ListScreen::ListScreen(Graph_lib::Window& window, MainScreen* main_scr):
window_ref(window), main_scr_pd(main_scr),
high_separator {h, j}, back_button {j, 50, 50, "Back", BackButton::back_but_callback, main_scr, this}
{
    window_ref.attach(back_button);
    back_button.hide();
}

void ListScreen::attach_to()
{   
    window_ref.attach(high_separator);
    back_button.show();
}
    
void ListScreen::detach_from()
{
    window_ref.detach(high_separator);
    back_button.hide();
}
    
void ListScreen::refresh()
{
    detach_from();
    attach_to();
}



