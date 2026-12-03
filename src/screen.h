#ifndef SCREEN
#define SCREEN

//Базовый класс для наших будущих экранов

#include "Graph_lib/Window.h"

class Screen
{
public:
    
    virtual ~Screen() = default;

    virtual void attach_to() = 0;
    
    virtual void detach_from() = 0;
    
    virtual void refresh() = 0;

protected:

};


#endif