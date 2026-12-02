#include "deadlines.h"

#include <algorithm>

int days_left(const Date &deadline, const Date &from)
{
    return days_between(from, deadline);
}

// у какого делайна дата раньше, тот срочнее
static bool is_earlier(const Deadline &a, const Deadline &b)
{
    return a.date < b.date;
}

std::vector<Deadline> nearest_deadlines(const std::vector<Deadline> &all, int n)
{
    // невыполненные
    std::vector<Deadline> result;
    for (const Deadline &d : all)
    {
        if (!d.done)
        {
            result.push_back(d);
        }
    }

    // сортировка по датам
    std::stable_sort(result.begin(), result.end(), is_earlier);

    // оставляем первые n
    if (n < 0)
    {
        n = 0;
    }
    if (static_cast<int>(result.size()) > n)
    {
        result.resize(n);
    }
    return result;
}
