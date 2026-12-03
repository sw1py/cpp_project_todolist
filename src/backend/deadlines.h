#ifndef DEADLINES_H // Проверка, что заголовок ещё не подключён.
#define DEADLINES_H

#include <string>

#include "date.h"

struct Deadline
{
    std::string date; // ДД.ММ.ГГГГ. Пустая строка означает отсутствие срока.
    std::string time; // ЧЧ:ММ
};

// true только для заданного срока с корректной датой и временем.
bool is_valid_deadline(const Deadline& deadline);

// При успехе записывает разницу в календарных днях в days. Время суток не учитывается.
// При некорректной дате дедлайна или отсчёта возвращает false.
// В этом случае days остаётся без изменений.
bool days_left(const Deadline &deadline, int &days, const new_Date &from = today());

#endif
