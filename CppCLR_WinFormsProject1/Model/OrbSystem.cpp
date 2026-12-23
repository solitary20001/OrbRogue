#include "OrbSystem.h"

int OrbSystem::at(int index) const
{
    return index >= 0 && index < used ? slots[index] : 0;
}

int OrbSystem::count(int kind) const
{
    int total = 0;
    for (int i = 0; i < used; ++i)
        if (slots[i] == kind) ++total;
    return total;
}

int OrbSystem::push(int kind)
{
    if (kind < 1 || kind > 3) return 0;
    int oldest = 0;
    if (used == limit)
    {
        oldest = slots[0];
        for (int i = 1; i < used; ++i) slots[i - 1] = slots[i];
        --used;
    }
    slots[used++] = kind;
    return oldest;
}

bool OrbSystem::expand()
{
    if (limit == 4) return false;
    ++limit;
    if (used == 3) slots[used++] = slots[0];
    return true;
}
