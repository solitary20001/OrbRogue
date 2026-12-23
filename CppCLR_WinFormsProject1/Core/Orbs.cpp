#include "../GameSession.h"

// 顯示推球結果，不消耗迴響或改變球列。
int GameSession::preview_level(int id,int kind) const
{
    int result=stacks(kind);
    int count=card_orb_count(id)+(echoChoicesRemaining>0 && id!=7 ? 1 : 0);
    for(int j=0;j<orb_count()+count-orb_capacity();j++){
        int out=j<orb_count()?orb_at(j):card_orb(id,j-orb_count());
        if(out==kind) ++result;
    }
    return result;
}

float GameSession::frost_rate() const
{
    return frost_rate_for(frost_lightning_level());
}

float GameSession::frost_rate_for(int level) const
{
    float rate=fusionArmorRegen*level;
    return smaller(1.8f,rate*0.4f);
}

float GameSession::frost_limit() const
{
    return frost_gain()*smaller(3,frostStacks);
}

float GameSession::lightning_bonus(int i) const
{
    return has_relic(3) && has_dot(i) ? 1.35f : 1.0f;
}

bool GameSession::has_dot(int target) const
{
    for (int j=0; j<DotSlots; ++j)
        if (dots[target][j].active) return true;
    return false;
}

int GameSession::count_orbs(int kind) const
{
    return player.orbs.count(kind);
}

double GameSession::total_damage() const
{
    double total=0;
    for(int i=0;i<Sources;i++) total+=dealt[i];
    return total;
}

int GameSession::stacks(int kind) const
{
    return kind==1?lightningStacks:kind==2?frostStacks:darkStacks;
}

// 演示輔助只補缺少的等級，不動球位、不重抽卡牌、不重複發放暗爆。
void GameSession::boost_demo()
{
    if (demoBoost || phase==2 || phase==3 || phase==DeathPhase) return;
    demoBoost = true;
    if (lightningStacks < 5) lightningStacks = 5;
    if (frostStacks < 5) frostStacks = 5;
    if (darkStacks < 5) darkStacks = 5;
    if (pendingDark < 5) pendingDark = 5;
    if (boss_stage() && entryDark < 5) entryDark = 5;
    if (darkCooldown > 2) darkCooldown = 2;
    for (int k=1; k<=3; ++k)
        if (evolution[k]==0) evolution[k]=1;
    // 已開啟進化畫面時，直接完成選擇並回到原本的流程。
    if (phase==EvolutionPhase)
    {
        evolving=0;
        phase=returnPhase;
        if (phase!=4) refresh_phase();
    }
}

void GameSession::check_evolution()
{
    if((phase!=1 && phase!=4 && phase!=0)) return;
    for(int k=1;k<=3;k++) if(!evolution[k] && stacks(k)>=5)
    {
        evolving=k;
        returnPhase=phase;
        phase=EvolutionPhase;
        return;
    }
}

bool GameSession::evolve(int slot)
{
    if(phase!=EvolutionPhase || slot<0 || slot>1 || !evolving) return false;
    evolution[evolving]=slot+1;
    evolving=0;
    phase=returnPhase;
    check_evolution();
    if(phase!=4 && phase!=EvolutionPhase) refresh_phase();
    return true;
}

// 層數只在推出球時增加，並保留到本局結束；兩種元素的融合取較低層數。
// 三組融合各自計算、互不消耗層數，所以可以同時生效。
int GameSession::frost_lightning_level() const
{
    return fusion_level(lightningStacks, frostStacks);
}

int GameSession::lightning_dark_level() const
{
    return fusion_level(lightningStacks, darkStacks);
}

int GameSession::frost_dark_level() const
{
    return fusion_level(frostStacks, darkStacks);
}

// 先減基礎上限的三成，再扣血祭的固定值，取得順序不影響結果。
float GameSession::pact_max_hp() const
{
    return playerMaxHP * 0.7f - 10.0f * cardCopies[8];
}

float GameSession::current_max_hp() const
{
    return has_relic(9) ? pact_max_hp() : playerMaxHP - 10.0f * cardCopies[8];
}

float GameSession::frost_gain() const
{
    return (frostArmor*0.50f + (has_relic(11) ? 6 : 0)) * (has_relic(18) ? 0.65f : 1.0f);
}

float GameSession::effective_lightning_radius() const
{
    return bigger(0, lightningRadius + 30.0f * cardCopies[1] - (has_relic(10) ? 35 : 0) - (evolution[1]==2 ? 30 : 0));
}

int GameSession::active_pairs() const
{
    return (frost_lightning_level()>0)+(lightning_dark_level()>0)+(frost_dark_level()>0);
}

float GameSession::elemental_damage_multiplier() const
{
    float factor=(1.0f+0.2f*cardCopies[8])*(rainbow_active()?1.2f:1.0f);
    if (cardCopies[10] && resonance_progress()==3) factor*=1.10f;
    if (cardCopies[24]) factor *= 1.0f+0.04f*active_pairs()*cardCopies[24];
    if (has_relic(16)) factor *= 1.0f+0.03f*chain;
    if (has_relic(17)) factor *= 1.30f;
    if(boss_stage() && armor()<=0) factor*=1.35f;
    return factor*(1+boost*infusions+0.10f*workshopBuff);
}

float GameSession::effective_lightning_dps() const
{
    float conductor = armor() > 0 ? 1.0f + 0.2f * cardCopies[4] : 1.0f;
    return (lightningDps * lightningStacks * (lightningStacks>=5?1.2f:1.0f) + 3.0f * frost_lightning_level() * cardCopies[19]) * conductor * elemental_damage_multiplier() * (has_relic(10) ? 1.65f : 1.0f) * (evolution[1]==2?1.35f:1.0f);
}

float GameSession::effective_dot_ratio() const
{
    // 手動給護甲、但還沒有冰球層數時，仍保留原本 50% DOT 的行為。
    int frostMultiplier = frostStacks > 0 ? frostStacks : 1;
    // 寒蝕加成乘在同一份 DOT 上，不再新增第二個 DOT。
    return (dotRatio + 0.08f * cardCopies[20]) * frostMultiplier * (1.0f + fusionDotBonus * frost_dark_level()) * (has_relic(11) ? 0.65f : 1.0f)
        * elemental_damage_multiplier();
}

float GameSession::effective_dark_damage() const
{
    int extraLayers = darkStacks > 1 ? darkStacks - 1 : 0;
    return (darkDamage + darkStackBonus * extraLayers * (darkStacks>=5?1.8f:1.0f) + 4.0f * cardCopies[3] + darkCharge + reserve + 5.0f * lightning_dark_level() * cardCopies[21]) * (has_relic(9) ? 2.0f : 1.0f)
        * elemental_damage_multiplier();
}

float GameSession::execute_threshold() const
{
    return smaller(1.0f, darkThreshold + 0.2f * cardCopies[16]);
}

int GameSession::dark_targets() const
{
    int count = 0;
    for (int i = 0; i < EnemyCount; ++i)
        if (alive(i) && enemy_distance(i) <= darkRadius) ++count;
    return count;
}

bool GameSession::can_trigger_dark() const
{
    return phase == 0 && !paused && health() > 0 && pendingDark > 0 && darkCooldown <= 0 && dark_targets() > 0;
}

void GameSession::channel_orb(int kind)
{
    if (kind < 1 || kind > 3) return;
    ++resolveDepth;
    int oldest = player.orbs.push(kind);
    if (oldest) evoke_orb(oldest);
    --resolveDepth;
    if(!resolveDepth) check_evolution();
    refresh_phase();
}

// 每組獨立取較低等級，卡牌與遺物不得虛增融合層數。
int GameSession::fusion_level(int a, int b) const
{
    return a < b ? a : b;
}

int GameSession::resonance_progress() const
{
    return (lightningStacks>=2)+(frostStacks>=2)+(darkStacks>=2);
}

// 球位脈衝共用戰鬥時鐘，沒有可命中對象時保留已就緒的電擊。
void GameSession::passive_step(float dt)
{
    thunderFlash=bigger(0,thunderFlash-dt);
    sparkFlash=bigger(0,sparkFlash-dt);
    if(!wave_alive_count()) return;
    float scale=orb_capacity()==4?1.5f:1.0f;
    reserve=smaller(12*scale,reserve+count_orbs(3)*scale*dt);
    if(count_orbs(2)) frostClock+=dt; else frostClock=0;
    if(frostClock>=2.99999f){ frostClock=0; player.add_armor(scale*count_orbs(2)); }
    if(evolution[2]==2 && (wallClock+=dt)>=3.99999f){ wallClock=0; player.add_armor(5); }
    int n=count_orbs(1);
    sparkClock=n?smaller(2,sparkClock+dt):0;
    int target=approachTarget;
    if(sparkClock<1.99999f || !alive(target) || enemy_distance(target)>attackRange) return;
    ++resolveDepth;
    sparkClock=0; sparkTarget=target; sparkFlash=0.25f;
    hit_enemy(target,3*n*scale*elemental_damage_multiplier());
    --resolveDepth;
    refresh_phase();
}

// ---------- 8. 三種推出效果 ----------
void GameSession::evoke_orb(int kind)
{
    if (has_relic(5) && lastEvoked == kind)
        player.heal(4, current_max_hp());
    if (has_relic(16) && lastEvoked && lastEvoked!=kind && chain<6) ++chain;
    if (has_relic(14) && lastEvoked==kind) player.add_armor(4);
    lastEvoked = kind;
    player.add_armor(2 * cardCopies[18]); proc(18);
    if (kind == 1) ++lightningStacks;
    else if (kind == 2)
    {
        ++frostStacks;
        player.add_armor(frost_gain());
        frostFlash = 0.85f;
    }
    else if (kind == 3)
    {
        ++darkStacks;
        ++pendingDark;                 // 轉為一發可由按鈕或 E 鍵使用的暗爆
    }
}

// 所有觸發方式走同一個單發入口。只有實際命中才扣次數和消耗蓄能。
bool GameSession::trigger_dark()
{
    if (!can_trigger_dark()) return false;
    darkCooldown = demoBoost ? 2.0f : 5.0f;
    float blastDamage = effective_dark_damage();
    proc(3);
    if(lightning_dark_level()) proc(21);
    float burnScale = elemental_damage_multiplier();
    darkCharge = 0;                // 本次範圍內的全部目標共用同一份蓄能快照
    reserve=0;
    --pendingDark;
    ++resolveDepth;
    if(darkFlash<=0.60f)
        for(int j=0;j<EnemyCount;++j)blastLoss[j]=0;
    darkFlash=1.05f;
    blastX=player.pos.X; blastY=player.pos.Y;
    for (int i = 0; i < EnemyCount; ++i)
    {
        if (!alive(i) || enemy_distance(i) > darkRadius) continue;
        // 引爆時才讀取黑球層數，先前保留的待爆球也能受益。
        float burnDamage=6.0f*cardCopies[6];
        if(has_relic(2)) burnDamage+=has_dot(i)?24.0f:12.0f;
        burnDamage*=burnScale;
        double before=dealt[Blast];
        if(enemies[i].point.HP<=enemy_max_hp(i)*execute_threshold() && enemies[i].point.HP>enemy_max_hp(i)*darkThreshold) proc(16);
        float mainHit=dark_damage_for(i,blastDamage);
        damage_enemy(i,mainHit,false,false,Blast);
        if(evolution[3]==1)
            player.heal(float(dealt[Blast]-before)*0.12f, current_max_hp());
        if(evolution[3]==2 && alive(i)) damage_enemy(i,mainHit*0.40f,false,false,Blast);
        blastLoss[i]+=float(dealt[Blast]-before);
        hitX[i]=enemies[i].pos.X; hitY[i]=enemies[i].pos.Y;
        if (alive(i) && burnDamage > 0) {proc(6);add_dot(i, burnDamage, 2.0f);}
    }
    --resolveDepth;
    refresh_phase();               // 每一次爆炸後都重新確認選卡、勝敗與目標
    return true;
}

float GameSession::dark_damage_for(int i, float damage) const
{
    return enemies[i].point.HP <= enemy_max_hp(i) * execute_threshold() ? damage * darkMultiplier : damage;
}
