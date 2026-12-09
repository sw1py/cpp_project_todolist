#ifndef OVERDUE_DEADLINE_H
#define OVERDUE_DEADLINE_H

#include "storage.h"

#include <string>
#include <vector>

// Возвращает копии просроченных задач, отсортированные по сроку.
std::vector<Task> get_overdue(const AppData& data);

bool complete_overdue(AppData& data, int task_id, const std::string& filename);

// Две пустые строки снимают срок, как и Task::set_deadline.
bool reschedule_overdue(AppData& data, int task_id, const std::string& new_date,
                        const std::string& new_time, const std::string& filename);

#endif
