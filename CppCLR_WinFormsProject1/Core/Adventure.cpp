#include "../GameSession.h"

float GameSession::challenge() const
{
    return hard && stage>=2 ? 1.10f:1.0f;
}

float GameSession::health_scale() const
{
    return hard && stage>=2 ? 1.15f:1.0f;
}

void GameSession::toggle_demo()
{
    if (phase != 2 && phase != 3 && health() > 0)
        player.set_demo(!player.demo_enabled());
}

// 每次結算都以剛打完的龍為基準，略過牠自己。
bool GameSession::can_rematch() const
{
    return boss_stage() && (phase==2 || phase==3);
}

int GameSession::other_dragon(int slot) const
{
    if (slot<0 || slot>1) return -1;
    return (dragon+1+slot)%3;
}

bool GameSession::challenge_dragon(int slot)
{
    if (!can_rematch() || slot<0 || slot>1) return false;
    dragon=other_dragon(slot);
    finalDragon=dragon;
    // 保留整局構築，只恢復首領戰入場資源，不重複發放商店或卡牌獎勵。
    player.set_health(current_max_hp());
    player.set_armor(entryArmor);
    pendingDark=entryDark;
    bonusShieldCharges=entryShields;
    guardUses=entryGuardUses;
    darkCooldown=darkCharge=reserve=storedPain=0;
    breakUsed=paused=false;
    kills=waveIndex=pendingChoices=0;
    approachTarget=lastTarget=sparkTarget=-1;
    player.pos.X=ArenaWidth/2.0f;
    player.pos.Y=ArenaHeight/2.0f;
    player.vel.V=player.vel.W=0;
    playerAttackCooldown=0.35f;
    attackFlash=darkFlash=frostFlash=impactFlash=sparkFlash=0;
    sparkClock=frostClock=wallClock=impactDamage=impactBlock=0;
    thunderHits=comboHits=blocks=0;
    for (int i=0;i<EnemyCount;++i) blastLoss[i]=hitX[i]=hitY[i]=0;
    phase=0;
    prepare_enemies();
    return true;
}

// 開始新一局
void GameSession::start_adventure(unsigned seed)
{
    hard=false;
    initialize(seed);
}

void GameSession::difficulty_menu(unsigned seed)
{
    start_adventure(seed);
    openingPhase=phase;
    phase=DifficultyPhase;
}

bool GameSession::choose_difficulty(int slot)
{
    if(phase!=DifficultyPhase || slot<0 || slot>1) return false;
    hard=slot==1;
    phase=openingPhase;
    return true;
}

void GameSession::initialize(unsigned seed)
{
    demoBoost = false;
    entryArmor = 0;
    entryDark = entryShields = entryGuardUses = 0;
    dragon = Ember;
    unsigned roll=seed*2654435761u;
    roll^=roll>>16;
    finalDragon=int(roll%3);
    marks=guardUses=shadowPressure=0;
    blastX=blastY=0;
    for(int j=0;j<EnemyCount;++j)blastLoss[j]=hitX[j]=hitY[j]=0;
    for(int i=0;i<=CardCount;i++){activations[i]=0;lastProc[i]=-99;}
    blocks = chain = comboHits = infusions = 0;
    impactDamage = impactBlock = 0;
    impactStyle = NormalBolt;
    randomState = seed == 0 ? 1 : seed;
    relicSeed = randomState ^ 0xa73151e9u;
    journey.reset(randomState ^ 0xc76ba839u);
    relicCount = lastEvoked = 0;
    storedPain = 0;
    breakUsed = false;
    for (int i=0; i<RelicCapacity; ++i) relics[i]=0;
    for (int i=0; i<=RelicCount; ++i) relicHits[i]=0;
    for (int i=0; i<3; ++i) relicOffers[i]=0;
    resolveDepth = 0;
    offersReady = false;
    stage = 1;
    shopPage = pulseHits = darkHits = 0;
    shop = Shop();
    draw_rosters();
    waveIndex = 0;

    evolving = returnPhase = workshopBuff = 0;
    for(int i=0;i<4;i++) evolution[i]=0;

    for(int i=0;i<Sources;i++) dealt[i]=0;
    absorbed=biggest=0;
    sparkClock=frostClock=reserve=wallClock=sparkFlash=0;
    sparkTarget=-1;thunderHits=0;thunderFlash=0;thunderCritical=false;
    pendingChoices = 1;
    kills = 0;
    lightningStacks = 0;
    frostStacks = 0;
    darkStacks = 0;
    pendingDark = 0;
    darkCooldown = 0;
    bonusShieldCharges = 0;
    echoChoicesRemaining = 0;
    darkCharge = 0;
    for (int i = 0; i <= CardCount; ++i) cardCopies[i] = 0;
    for (int i = 0; i < 3; ++i) offeredCards[i] = 0;
    openingChoice = true;
    paused = false;
    phase = 1;
    elapsed = 0;
    approachTarget = -1;
    attackFlash = 0;
    darkFlash = 0;
    frostFlash = 0;
    impactFlash = 0;
    lastTarget = -1;
    playerAttackCooldown = 0.35f;

    bool keepDemo = player.demo_enabled();
    player = Player(playerMaxHP);
    player.set_demo(keepDemo);
    player.pos.X = ArenaWidth / 2.0f;
    player.pos.Y = ArenaHeight / 2.0f;

    player.vel.V = playerSpeed;
    player.vel.W = 0;

    prepare_enemies();
    offer_relics();
}

bool GameSession::boss_stage() const
{
    return stage == FinalStage;
}

bool GameSession::is_boss(int i) const
{
    return boss_stage() && i == 0;
}

int GameSession::wave_number() const
{
    return waveIndex + 1;
}

int GameSession::wave_enemy_count() const
{
    return boss_stage() ? 1 : waveIndex == 2 ? 1 : 2;
}

int GameSession::stage_enemy_count() const
{
    return boss_stage() ? 1 : EnemyCount;
}

int GameSession::stage_wave_count() const
{
    return boss_stage() ? 1 : WaveCount;
}

// ---------- 6. 小工具：不用 STL 容器或全域 rand ----------
float GameSession::smaller(float a, float b)
{
    return a < b ? a : b;
}

float GameSession::bigger(float a, float b)
{
    return a > b ? a : b;
}

float GameSession::bounded(float value, float minimum, float maximum)
{
    return smaller(maximum, bigger(minimum, value));
}

float GameSession::distance(const position& a, const position& b)
{
    float dx = a.X - b.X;
    float dy = a.Y - b.Y;
    return std::sqrt(dx * dx + dy * dy);
}

float GameSession::random_unit()
{
    // 簡單整數亂數：同一 seed 可重現同一局，而且不會改到別處使用的 rand。
    randomState = randomState * 1664525u + 1013904223u;
    return ((randomState >> 8) & 0x00ffffffu) / 16777216.0f;
}

void GameSession::refresh_phase()
{
    if (phase==EvolutionPhase || resolveDepth > 0 || phase == 4 || phase == 5 || phase == EventPhase) return;
    if (health() <= 0) { phase = 3; clear_offers(); return; }
    // 清波時先停止戰鬥，退場結束才產生獎勵或結算。
    if (phase == 0 && wave_alive_count() == 0)
    {
        for (float left : deathLeft)
            if (left > 0) { phase = DeathPhase; return; }
    }
    if (stage==1 && kills==EnemyCount &&
        relicCount < 2)
    {
        offer_relics();
        return;
    }
    if (pendingChoices > 0)
    {
        phase = 1;
        if (!offersReady) make_offers();
        return;
    }
    clear_offers();
    // 選牌完成才生成下一波。
    if (waveIndex + 1 < stage_wave_count() && wave_alive_count() == 0)
        spawn_next_wave();
    for (int i = 0; i < EnemyCount; ++i)
    {
        if (alive(i)) { phase = 0; return; }
    }
    if (stage < FinalStage)
    {
        phase = 4;
        shopPage = 0;
        for (int i = 0; i < 3; ++i) shop.sold[i] = false;
        make_offers();
        // 先固定商店的三張牌。結算事件後直接進商店，不能重抽或再領一次。
        prepare_event();
        if(phase==4) open_extras();
        return;
    }
    phase = 2;
}
