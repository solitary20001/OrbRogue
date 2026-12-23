#include "../GameSession.h"

// 獨立抽遺物，避免只因預覽遺物而改變卡池與敵人亂數。
int GameSession::relic_roll(int limit)
{
    relicSeed = relicSeed * 1664525u + 1013904223u;
    return (relicSeed >> 8) % limit;
}

void GameSession::offer_relics()
{
    // 保底普通、稀有各一。第三格可能升為傳說，最後打散位置。
    int tiers[3] = {0, 1, relic_roll(100) < legend_chance() ? 2 : 0};
    for (int slot=0; slot<3; ++slot)
    {
        int pool[RelicCount], count=0;
        for (int id=1; id<=RelicCount; ++id)
        {
            if (has_relic(id) || relic_tier(id)!=tiers[slot]) continue;
            if (id==9 && pact_max_hp()<30) continue;
            bool duplicate=false;
            for (int j=0;j<slot;++j)
                if (relicOffers[j]==id) duplicate=true;
            if (!duplicate) pool[count++]=id;
        }
        relicOffers[slot]=pool[relic_roll(count)];
    }
    for (int i=2; i>0; --i)
    {
        int j=relic_roll(i+1);
        int temp=relicOffers[i];
        relicOffers[i]=relicOffers[j];
        relicOffers[j]=temp;
    }
    phase=5;
}

int GameSession::relic_tier(int id) { return Relic(id).tier(); }

int GameSession::legend_chance() const
{
    return openingChoice ? 35 : 65;
}

bool GameSession::has_relic(int id) const
{
    if (id <= 0) return false;
    for (int i=0; i<RelicCapacity; ++i) if (relics[i]==id) return true;
    return false;
}

bool GameSession::choose_relic(int slot)
{
    if (phase!=5 || slot<0 || slot>=3 || relicCount>=2) return false;
    int id = relicOffers[slot];
    if (!can_add_relic(id)) return false;
    add_relic(id);
    phase = 0;
    refresh_phase();
    return true;
}

bool GameSession::rainbow_active() const
{
    return has_relic(6) && count_orbs(1) && count_orbs(2) && count_orbs(3);
}

bool GameSession::can_add_relic(int id) const
{
    return id >= 1 && id <= RelicCount && relicCount < RelicCapacity &&
        !has_relic(id) && (id != 9 || pact_max_hp() >= 30);
}

void GameSession::add_relic(int id)
{
    relics[relicCount++] = id;
    if (id == 9) player.set_health(smaller(health(), current_max_hp()));
}
