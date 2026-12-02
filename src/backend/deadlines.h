#pragma once

#include <string>
#include <vector>

#include "date.h"

// один дедлайн: какая задача и к какой дате её нужно сделать
struct Deadline
{
    int task_id = 0;
    std::string title;
    Date date;         // дата дедлайна
    bool done = false; // true - задача уже выполнена
};

// Сколько дней осталось до дедлайна:
// 0 - дедлайн сегодня, больше 0 - ещё есть время, меньше 0 - просрочено.
int days_left(const Date &deadline, const Date &from = today());

// Возвращает n дедлайнов, до которых осталось меньше всего времени.
// Самый срочный - первым. Просроченные идут раньше всех.
// Выполненные задачи (done == true) пропускаются.
// Если подходящих дедлайнов меньше n, вернётся столько, сколько есть.
// Исходный список all не меняется.
std::vector<Deadline> nearest_deadlines(const std::vector<Deadline> &all, int n);
