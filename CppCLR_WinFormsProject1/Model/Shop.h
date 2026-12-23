#pragma once

class Shop
{
public:
    bool sold[3] = {};
    int prices[3] = {30, 50, 70};
    bool extraSold[3] = {};
    int stockRelic = 0, forgeCards[3] = {};
    bool can_buy(int slot, int money, bool allowHealing) const;
};
