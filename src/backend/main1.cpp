#include "calendar.h"

#include <cctype>
#include <iomanip>
#include <iostream>
#include <string>

static void print_calendar(const Calendar &c)
{

    std::cout << "\n  " << month_name(c.month()) << " " << c.year() << "\n";

    // сколько дней в месяце и с какого дня недели он начинается (1..7)
    MonthInfo info = month_info(c.year(), c.month());
    std::cout << "  Дней: " << info.days
              << ", начинается с дня недели №" << info.first_weekday << "\n\n";

    // setw считает байты, а русские буквы в UTF-8 занимают по 2 байта,
    // поэтому названия дней выравниваем пробелами вручную (по 6 символов на день)
    std::cout << "  ";
    for (int i = 0; i < 7; ++i)
        std::cout << "   " << weekday_short(i) << " ";
    std::cout << "\n";

    MonthTable t = c.grid();
    const Date &sel = c.selected();

    for (int r = 0; r < 6; ++r)
    {
        std::cout << "  ";
        for (int col = 0; col < 7; ++col)
        {
            const Cell &cell = t[r][col];
            std::string s = std::to_string(cell.date.day);

            char L = ' ', R = ' ';
            if (cell.is_today)
            {
                L = '[';
                R = ']';
            }
            else if (cell.date == sel)
            {
                L = '<';
                R = '>';
            }

            std::string out;
            out += L;
            out += cell.in_month ? s : ("(" + s + ")");
            out += R;

            std::cout << std::setw(6) << out;
        }
        std::cout << "\n";
    }
    std::cout << "\n  Выбрано: " << date_to_string(sel) << "\n";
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
            break;

        char ch = cmd[0];
        if (ch == 'q' || ch == 'Q')
            break;
        else if (ch == 'n' || ch == 'N')
            c.next_month();
        else if (ch == 'p' || ch == 'P')
            c.prev_month();
        else if (ch == 't' || ch == 'T')
            c.go_today();
        else if (std::isdigit(static_cast<unsigned char>(ch)))
        {
            try
            {
                int day = std::stoi(cmd);
                if (day >= 1 && day <= days_in_month(c.year(), c.month()))
                    c.select({c.year(), c.month(), day});
            }
            catch (...)
            {
            }
        }
    }
    return 0;
}
