#ifndef DEAD_GRAPH
#define DEAD_GRAPH

#include "backend/Task.h"
#include "design.h"
#include <vector>

class DeadlButton : public Graph_lib::ActionButton
{
public:
    DeadlButton(Graph_lib::Point position, const std::function<void(int)>& open_entry);
    void show_task(const Task& task);

private:
    int id = 0;
};

class RightPanel
{
public:
    static constexpr int limit = 5;

    void attach(Graph_lib::Window& window, const std::function<void(int)>& open_entry);
    void refresh(std::size_t task_count, const std::string& today, const std::vector<Task>& upcoming);

private:
    Graph_lib::Label* date_text = nullptr;
    Graph_lib::Label* task_count_text = nullptr;
    Graph_lib::Label* empty_text = nullptr;
    Graph_lib::Vector_ref<DeadlButton> buttons;
};

#endif
