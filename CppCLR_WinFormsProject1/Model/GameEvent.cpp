#include "GameEvent.h"

void GameEvent::reset(unsigned initialSeed)
{
    seed = initialSeed;
    next = 0;
    for (int i = 0; i < 3; ++i) history[i] = 0;
    clear();
}

// 換事件只清空這次的選項，保留前一關的選擇。
void GameEvent::clear()
{
    kind = relic = element = 0;
    choice = -1;
    chestWon = false;
    for (int i = 0; i < 3; ++i) cards[i] = 0;
}

int GameEvent::roll(int limit)
{
    if (limit <= 0) return 0;
    seed = seed * 1664525u + 1013904223u;
    return int((seed >> 8) % limit);
}
