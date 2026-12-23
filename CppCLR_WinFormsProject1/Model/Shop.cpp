#include "Shop.h"

bool Shop::can_buy(int slot, int money, bool allowHealing) const
{
    return slot >= 0 && slot < 3 && !sold[slot] && money >= prices[slot]
        && (slot != 0 || allowHealing);
}
