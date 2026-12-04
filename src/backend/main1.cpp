/*

#include "calendar.h"

#include <iomanip>
#include <iostream>
#include <string>

static void print_calendar(const Calendar &c)
{
    const int year = c.year();
    const int month = c.month();
    std::cout << "\n  " << month_name(month) << " " << year << "\n";

    const MonthInfo info = month_info(year, month);
    std::cout << "  Дней: " << info.days
              << ", начинается с дня недели №" << info.first_weekday << "\n\n";

    std::cout << "  ";
    for (int i = 0; i < 7; ++i)
        std::cout << "   " << weekday_short(i) << " ";
    std::cout << "\n";

    const new_Date now = today();
    const new_Date &selected = c.selected();
    const bool show_today = now.year == year && now.month == month;
    const bool show_selected = selected.year == year && selected.month == month;
    int column = info.first_weekday - 1;

    std::cout << "  ";
    for (int blank = 0; blank < column; ++blank)
    {
        std::cout << std::setw(6) << "";
    }

    for (int day = 1; day <= info.days; ++day)
    {
        if (column == 7)
        {
            std::cout << "\n  ";
            column = 0;
        }

        std::string label = " " + std::to_string(day) + " ";
        if (show_today && day == now.day)
        {
            label.front() = '[';
            label.back() = ']';
        }
        else if (show_selected && day == selected.day)
        {
            label.front() = '<';
            label.back() = '>';
        }
        std::cout << std::setw(6) << label;
        ++column;
    }
    std::cout << "\n\n  Выбрано: " << date_to_string(selected) << "\n";
}

int main()
{
    Calendar c;

    std::cout << "Календарь. Команды:\n"
                 "  n — следующий месяц\n"
                 "  p — предыдущий месяц\n"
                 "  t — сегодня\n"
                 "  1..31 — выбрать день\n"
                 "  q — выход\n";

    while (true)
    {
        print_calendar(c);
        std::cout << "\n> ";

        std::string cmd;
        if (!std::getline(std::cin, cmd) || cmd.empty())
        {
            break;
        }

        if (cmd == "q" || cmd == "Q")
        {
            break;
        }
        else if (cmd == "n" || cmd == "N")
        {
            c.next_month();
        }
        else if (cmd == "p" || cmd == "P")
        {
            c.prev_month();
        }
        else if (cmd == "t" || cmd == "T")
        {
            c.go_today();
        }
        else if (cmd.size() <= 2 && cmd.find_first_not_of("0123456789") == std::string::npos)
        {
            const int day = std::stoi(cmd);
            if (!c.select({c.year(), c.month(), day}))
            {
                std::cout << "В этом месяце нет такого дня.\n";
            }
        }
        else
        {
            std::cout << "Введите команду или номер дня.\n";
        }
    }
    return 0;
}

*/