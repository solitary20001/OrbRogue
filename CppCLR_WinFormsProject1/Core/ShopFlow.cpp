#include "../GameSession.h"

// 額外商品以入店時的固定清單為準。
void GameSession::stock_extras()
{
    int pool[CardCount+RelicCount], n=0;
    if(!shop.extraSold[0])
    {
        for(int i=1;i<=RelicCount;i++) if(i!=shop.stockRelic && can_add_relic(i)) pool[n++]=i;
        if(n) shop.stockRelic=pool[relic_roll(n)];
    }
    n=0;
    for(int i=1;i<=CardCount;i++) if(can_forge(i)) pool[n++]=i;
    for(int i=0;i<3;i++)
    {
        shop.forgeCards[i]=0;
        if(!n) continue;
        int j=relic_roll(n);
        shop.forgeCards[i]=pool[j];
        pool[j]=pool[--n];
    }
}

void GameSession::open_extras()
{
    for(int i=0;i<3;i++) shop.extraSold[i]=false;
    shop.stockRelic=0;
    stock_extras();
    check_evolution();
}

void GameSession::forge(int id)
{
    ++cardCopies[id];
    if(id==2) ++bonusShieldCharges;
    if(id==12) {player.add_armor(6);proc(12);}
}

bool GameSession::extra_available(int i) const
{
    if(phase!=4 || i<0 || i>2 || shop.extraSold[i]) return false;
    if(i==0) return gold()>=90 && can_add_relic(shop.stockRelic);
    if(i==2) return gold()>=120 && orb_capacity()==3;
    for(int j=0;j<3;j++) if(can_forge(shop.forgeCards[j])) return gold()>=45;
    return false;
}

bool GameSession::extra_buy(int slot)
{
    if(slot<0 || slot>2 || (shopPage!=3 && shopPage!=4)) return false;
    int item=shopPage==4?1:slot;
    if(!extra_available(item)) return false;
    if(item==1 && shopPage==3) {shopPage=4; return true;}
    if(item==1 && !can_forge(shop.forgeCards[slot])) return false;
    if(item==0) {player.pay(90); add_relic(shop.stockRelic);}
    if(item==1) {player.pay(45); forge(shop.forgeCards[slot]);}
    if(item==2) {player.pay(120); player.orbs.expand();}

    if(orb_count()) evoke_orb(orb_at(0));
    player.add_armor(15);
    ++workshopBuff;
    shop.extraSold[item]=true;
    if(!shop.sold[2]) for(int i=0;i<3;i++)
        if(!card_eligible(offeredCards[i])) offeredCards[i]=other_shop_card();
    shopPage=0;
    check_evolution();
    return true;
}

bool GameSession::can_buy(int slot) const
{
    return phase == 4 && shop.can_buy(slot, gold(), stage == 2 || health() < current_max_hp());
}

bool GameSession::shop_select(int slot)
{
    if (phase != 4 || slot < 0 || slot >= 3) return false;
    if(shopPage==3 || shopPage==4) return extra_buy(slot);
    int item = shopPage == 0 ? slot : shopPage;
    if (!can_buy(item)) return false;
    if (shopPage == 0 && item != 0)
    {
        shopPage = item; // 預覽時不扣款，返回也不重抽
        return true;
    }
    if (item == 2 && (!offersReady || !card_eligible(offeredCards[slot]))) return false;
    player.pay(shop.prices[item]);
    shop.sold[item] = true;
    if (item == 0)
    {
        float heal = bounded(current_max_hp() - health(), 0, 35);
        player.heal(heal, current_max_hp());
        if (stage == 2) player.add_armor(35 - heal);
    }
    if (item == 1) { ++infusions; evoke_orb(slot + 1); } // 直接強化，不改動球位
    if (item == 2) apply_card(offeredCards[slot]);
    shopPage = 0;
    if(item==2)
    {
        int id=offeredCards[slot];
        if(!shop.extraSold[0] && !can_add_relic(shop.stockRelic))
            for(int j=1;j<=RelicCount;j++)
                if(can_add_relic(j)){ shop.stockRelic=j; break; }
        if(!shop.extraSold[1])
        {
            int count=0;
            bool included=false;
            for(int j=0;j<3;j++) if(can_forge(shop.forgeCards[j]))
            {
                if(shop.forgeCards[j]==id) included=true;
                shop.forgeCards[count++]=shop.forgeCards[j];
            }
            if(!included && count<3 && can_forge(id)) shop.forgeCards[count++]=id;
            while(count<3) shop.forgeCards[count++]=0;
        }
    }
    check_evolution();
    return true;
}

bool GameSession::exit_store()
{
    return leave_shop();
}

bool GameSession::leave_shop()
{
    if (phase != 4 || shopPage != 0 || stage >= FinalStage) return false;
    clear_offers();
    clear_event();
    if(stage==2) dragon=finalDragon;
    ++stage;
    breakUsed = false;
    player.add_armor(6 * cardCopies[12]); proc(12);
    phase = waveIndex = kills = 0;
    approachTarget = lastTarget = -1;
    attackFlash = darkFlash = frostFlash = impactFlash = 0;
    playerAttackCooldown = 0.35f;
    player.pos.X = ArenaWidth / 2.0f;
    player.pos.Y = ArenaHeight / 2.0f;
    if (boss_stage())
    {
        entryArmor=armor();
        entryDark=pendingDark;
        entryShields=bonusShieldCharges;
        entryGuardUses=guardUses;
    }
    prepare_enemies(); // 只重建敵人，保留本局的元素、卡牌與戰鬥時間
    return true;
}

bool GameSession::can_forge(int id) const
{
    // 唯一牌、血祭契約及已達效果上限的牌不進工坊。決戰前排除只靠擊殺或再選牌生效的牌。
    if (!card_eligible(id) || !cardCopies[id] || id==8) return false;
    return stage == 1 || (id != 5 && id != 9 && id != 17);
}

int GameSession::other_shop_card()
{
    int pool[CardCount], count=0;
    for (int id=1; id<=CardCount; ++id)
    {
        if (!card_eligible(id)) continue;
        bool used=false;
        for (int i=0; i<3; ++i)
            if (offeredCards[i]==id || journey.cards[i]==id) used=true;
        if (!used) pool[count++]=id;
    }
    return count ? pool[event_roll(count)] : 0;
}
