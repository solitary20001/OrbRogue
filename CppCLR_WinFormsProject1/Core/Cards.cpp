#include "../GameSession.h"

void GameSession::proc(int id)
{
    if(!cardCopies[id]) return;
    ++activations[id];
    lastProc[id]=elapsed;
}

bool GameSession::exhausted(int id) const
{
    return (id==7 && !echoChoicesRemaining) || (id==2 && guardUses>=cardCopies[2]);
}

bool GameSession::card_eligible(int id) const
{
    if (id < 1 || id > CardCount) return false;
    if (Card(id).unique() && cardCopies[id] > 0) return false;
    if (id == 16 && execute_threshold() >= 1.0f) return false;
    if (id == 8 && current_max_hp() - 10.0f < 30.0f) return false;
    return true;
}

int GameSession::card_orb_count(int id) { return Card(id).orb_count(); }
int GameSession::card_orb(int id, int index) { return Card(id).orb_at(index); }

// ---------- 5. 三選一與先進先出球位 ----------
bool GameSession::choose_offer(int slot)
{
    if (slot < 0 || slot >= 3 || !offersReady) return false;
    return choose_card(offeredCards[slot]);
}

// 以牌號套用選擇，結算後檢查元素進化。
bool GameSession::choose_card(int id)
{
    if (phase != 1 || pendingChoices <= 0 || !card_eligible(id)) return false;
    clear_offers();                    // 即使下一次仍是選卡狀態，也必須抽新的一組
    --pendingChoices;
    openingChoice = false;
    apply_card(id);
    check_evolution();
    refresh_phase();
    return true;
}

void GameSession::apply_card(int id)
{
    ++resolveDepth;
    ++cardCopies[id];
    if (id == 12) { player.add_armor(6); proc(12); }
    if (id == 2) ++bonusShieldCharges;
    if (id == 7) echoChoicesRemaining = 2;
    if (id == 8) player.set_health(smaller(health(), current_max_hp()));
    heal_after_choice();              // 先套用新被動與生機治療，再處理本次推球

    for (int i = 0; i < card_orb_count(id); ++i) channel_orb(card_orb(id, i));
    if (echoChoicesRemaining > 0 && (id!=7))
    {
        channel_orb(card_orb(id, 0));
        proc(7);
        --echoChoicesRemaining;        // 額外推球不算另一張選牌，不再觸發迴響或治療
    }
    --resolveDepth;
}

void GameSession::clear_offers()
{
    offersReady = false;
    for (int i = 0; i < 3; ++i) offeredCards[i] = 0;
}

void GameSession::make_offers()
{
    int pool[CardCount];
    int count = 0;
    for (int id = 1; id <= CardCount; ++id)
        if (card_eligible(id)) pool[count++] = id;
    for (int slot = 0; slot < 3; ++slot)
    {
        offeredCards[slot] = 0;
        if (count <= 0) continue;
        int index = (int)(random_unit() * count);
        if (index >= count) index = count - 1;
        offeredCards[slot] = pool[index];
        pool[index] = pool[count - 1];
        --count;
    }
    offersReady = true;
}

void GameSession::heal_after_choice()
{
    if (cardCopies[9] <= 0) return;
    proc(9);
    float heal = 6.0f * cardCopies[9];
    float missing = bigger(0, current_max_hp() - health());
    float restored = smaller(missing, heal);
    player.heal(restored, current_max_hp());
    player.add_armor((heal - restored) * 0.5f);
}
