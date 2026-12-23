#pragma once

class GameEvent
{
    unsigned seed = 0;
public:
    int kind = 0, choice = -1, relic = 0, element = 0, cards[3] = {};
    int history[3] = {}, next = 0;
    bool chestWon = false;
    void reset(unsigned initialSeed);
    void clear();
    int roll(int limit);
};
