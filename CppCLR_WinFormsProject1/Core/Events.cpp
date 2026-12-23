#include "../GameSession.h"

int GameSession::event_roll(int limit)
{
    return journey.roll(limit);
}

void GameSession::clear_event()
{
    journey.clear();
}

void GameSession::prepare_event()
{
    clear_event();
    if (stage<1 || stage>=FinalStage) return;
    // 兩次商店前各一件。第一關接受委託後，第二關優先接續。

    int rare[RelicCount], legend[RelicCount], nr=0, nl=0;
    for (int i=1; i<=RelicCount; ++i)
    {
        if (!can_add_relic(i)) continue;
        if (relic_tier(i)==1) rare[nr++]=i;
        if (relic_tier(i)==2) legend[nl++]=i;
    }
    int elements[3], ne=0;
    if (lightningStacks>0) elements[ne++]=1;
    if (frostStacks>0) elements[ne++]=2;
    if (darkStacks>0) elements[ne++]=3;
    int owned[CardCount], nc=0;
    for (int id=1; id<=CardCount; ++id)
        if (can_forge(id)) owned[nc++]=id;

    int pool[9], count=0, previous=journey.history[0];
    if (stage==1) { pool[count++]=Seed; pool[count++]=Rescue; }
    if (previous!=Dynamo) pool[count++]=Dynamo;
    if (previous!=Moonwell) pool[count++]=Moonwell;
    if (nr && previous!=Altar) pool[count++]=Altar;
    if (ne && previous!=Core) pool[count++]=Core;
    if (previous!=Merchant) pool[count++]=Merchant;
    if (nl && previous!=Chest) pool[count++]=Chest;
    if (nc && previous!=Workshop) pool[count++]=Workshop;
    if (!count) return;
    journey.kind = journey.next ? journey.next : pool[event_roll(count)];
    journey.next = NoEvent;
    journey.history[stage-1]=journey.kind;
    switch (journey.kind)
    {
    case Altar: journey.relic=rare[event_roll(nr)]; break;
    case Core: journey.element=elements[event_roll(ne)]; break;
    case Merchant:
        for (int i=0; i<2; ++i) journey.cards[i]=other_shop_card();
        break;
    case Chest: journey.relic=legend[event_roll(nl)]; break;
    case Workshop:
        for (int i=0; i<2 && nc; ++i)
        {
            int k=event_roll(nc);
            journey.cards[i]=owned[k];
            owned[k]=owned[--nc];
        }
        break;
    }
    phase=EventPhase;
}

bool GameSession::can_choose_event(int slot) const
{
    if (phase!=EventPhase || journey.kind==NoEvent || journey.choice!=-1 || slot<0 || slot>2) return false;
    if (slot==2) return true; // 直接前往商店
    switch (journey.kind)
    {
    case Altar: return can_add_relic(journey.relic) && (slot==0 ? health()>15 : gold()>=35);
    case Core:
        return slot==1 || (journey.element==1 && lightningStacks>0) ||
            (journey.element==2 && frostStacks>0) || (journey.element==3 && darkStacks>0);
    case Merchant:
        return card_eligible(journey.cards[slot]) && (slot==0 ? gold()>=40 : health()>18);
    case Chest: return slot==0 || (health()>12 && can_add_relic(journey.relic));
    case Workshop: return gold()>=20 && can_forge(journey.cards[slot]);
    case Seed: return slot==1 || gold()>=15;
    case Rescue: return slot==1 || health()>10;
    case Dynamo: return slot==1 || gold()>=20;
    case Moonwell: case Garden: case Reunion:
        return true;
    default: return false;
    }
}

bool GameSession::choose_event(int slot)
{
    if (!can_choose_event(slot)) return false;
    journey.choice=slot;
    if (slot!=2)
    {
        switch (journey.kind)
        {
        case Seed:
            if (!slot) { player.pay(15); journey.next=Garden; }
            else player.add_armor(12);
            break;
        case Rescue:
            if (!slot) { player.spend_health(10); journey.next=Reunion; }
            else player.earn(12);
            break;
        case Garden:
            if (!slot) { evoke_orb(2); evoke_orb(2); }
            else { evoke_orb(1); evoke_orb(3); }
            break;
        case Reunion:
            if (!slot) { player.earn(35); player.add_armor(12); }
            else { ++bonusShieldCharges; pendingDark+=2; }
            break;
        case Dynamo:
            if (!slot) { player.pay(20); evoke_orb(1); }
            else player.add_armor(10);
            break;
        case Moonwell:
            if (!slot) player.heal(20, current_max_hp());
            else { ++pendingDark; player.add_armor(5); }
            break;
        case Altar:
            if (slot==0) player.spend_health(15);
            else player.pay(35);
            add_relic(journey.relic);
            break;
        case Core:
            if (slot==1) player.earn(10);
            else
            {
                // 只調整層數，不觸發推球、加甲或增加待爆次數。
                lightningStacks += journey.element==1 ? -1 : 1;
                frostStacks += journey.element==2 ? -1 : 1;
                darkStacks += journey.element==3 ? -1 : 1;
            }
            break;
        case Merchant:
            if (slot==0) player.pay(40);
            else player.spend_health(18);
            apply_card(journey.cards[slot]);
            break;
        case Chest:
            if (slot==0) player.earn(20);
            else
            {
                journey.chestWon=event_roll(100)<50;
                if (journey.chestWon) add_relic(journey.relic);
                else player.spend_health(12);
            }
            break;
        case Workshop:
        {
            int id=journey.cards[slot];
            player.pay(20);
            forge(id);
            break;
        }
        }
        // 強化到上限或獲得深淵契印時，只補上不再符合條件的選項。
        for (int i=0; i<3; ++i)
            if (!card_eligible(offeredCards[i])) offeredCards[i]=other_shop_card();
    }
    phase=4;
    open_extras();
    return true;
}
