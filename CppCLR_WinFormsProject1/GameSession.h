#pragma once

#include <cmath>
#include "data_format.h"

#include "Model/Player.h"
#include "Model/Enemy.h"
#include "Model/Projectile.h"
#include "Model/Card.h"
#include "Model/Relic.h"
#include "Model/Shop.h"
#include "Model/GameEvent.h"

// 一局冒險的協調者。各物件由本局直接持有，重新開始不需要手動釋放記憶體。
class GameSession
{
public:
    Player player;
    float random_unit();
    EnemyTeam enemies;
    Shop shop;
    GameEvent journey;
    float health() const { return player.health(); }
    float armor() const { return player.armor(); }
    int gold() const { return player.gold(); }
    int orb_count() const { return player.orbs.size(); }
    int orb_capacity() const { return player.orbs.capacity(); }
    int orb_at(int index) const { return player.orbs.at(index); }

    static const int EnemyCount = 5;
    static const int DeathPhase = 10;
    float deathLeft[EnemyCount] = {};
    float death_duration(int i) const;
    bool demo_enabled() const { return player.demo_enabled(); }
    void toggle_demo();
    bool demoBoost = false;
    void boost_demo();
    bool can_rematch() const;
    int other_dragon(int slot) const;
    bool challenge_dragon(int slot);
    float entryArmor = 0;
    int entryDark = 0, entryShields = 0, entryGuardUses = 0;
    static const int OrbCapacity = 3;
    static const int TickMilliseconds = 50;
    static const int ArenaWidth = 1000;
    static const int ArenaHeight = 600;
    static const int DotSlots = 32;
    static const int CardCount = Card::Count;
    float secondHpFactor = 4.0f;
    float secondShotBonus = 10;
    int pulseHits, darkHits;
    static const int RelicCount = Relic::Count;
    static const int RelicCapacity = 6; // 兩次選擇、祭壇、寶箱及兩次商店
    int relicOffers[3], relics[RelicCapacity], relicCount;
    int relicHits[RelicCount+1], lastEvoked;
    float storedPain;
    bool breakUsed;
    unsigned relicSeed;
    static const int WaveCount = 3;
    static const int BossKind = 10;
    static const int FinalStage = 3;
    int finalDragon, marks;
    int activations[CardCount+1], guardUses;
    float lastProc[CardCount+1];

    enum Dragon { Ember, Glacier, Eclipse };
    int dragon = Ember;
    enum Bolt { NormalBolt, Spark, Fang, Boulder, Seal, Flame, Crystal, Shadow };
    int impactStyle = NormalBolt;
    float impactDamage = 0, impactBlock = 0;
    static const int EventPhase = 6;
    enum Encounter { NoEvent, Altar, Core, Merchant, Chest, Workshop,
        Seed, Rescue, Dynamo, Moonwell, Garden, Reunion };
    int blocks, chain, comboHits, infusions;
    float boost = 0.22f;

    // ---------- 1. 可調整數值：initialize 不會覆蓋這些設定 ----------
    float playerSpeed = 72.0f;
    float attackDamage = 10.0f;
    float attackRange = 220.0f;
    float attackInterval = 0.75f;
    float playerMaxHP = 145.0f;
    float lightningRadius = 155.0f;
    float lightningDps = 8.0f;
    float frostArmor = 20.0f;
    float dotRatio = 0.5f;
    float dotDuration = 3.0f;
    float darkRadius = 190.0f;
    float darkDamage = 24.0f;
    float darkStackBonus = 6.0f;
    float darkThreshold = 0.35f;
    float darkMultiplier = 1.5f;
    float fusionArmorRegen = 2.0f;
    float fusionAttackDamage = 4.0f;
    float fusionDotBonus = 0.25f;
    int stage;
    // 前兩關陣容在重開時一次抽好，第三關不讀取這個陣列表。
    int roster[2][EnemyCount];
    // 龍息傷害在蓄力時鎖定。
    float breathWindow = 2.5f;
    float breathPower[2] = {28, 38};
    float breathDelay, breathWait, breathLeft, breathDamage, breathFlash;
    int breathsCast;
    // 蓄力後固定危險區的位置與方向。
    bool avoided=false;
    float castX=0,castY=0,castAngle=0;
    int dodges=0;

    static const int DifficultyPhase=9;
    bool hard=false;
    int openingPhase=0;
    bool secondCast=false;
    float followFlash=0; // 追擊判定後的視覺餘波
    float followLeft=0, followX=0, followY=0, followAngle=0;
    int fireTicks=0;

    struct EnemyType { float hp, speed, damage, interval, rageDamage, rageInterval; };
    EnemyType types[BossKind + 1] = {
        {60,36,2,2.25f,0,0},   // 遊蕩者
        {120,55,2,2.65f,0,0},  // 迅爪
        {150,28,4,2.7f,0,0},  // 鐵殼
        {260,32,5,2.4f,6,1.8f}, // 核心看守
        {50,62,2,2.1f,0,0},   // 疾風蝠
        {70,24,3,2.85f,0,0},   // 石芽
        {130,46,2,2.35f,0,0},  // 雷刺，每第三次射擊加傷
        {140,34,4,2.6f,0,0},  // 熔蠶，半血後射擊減弱
        {230,58,3,2.05f,4,1.55f}, // 追影狼王
        {290,22,6,3.2f,8,2.6f}, // 岩冠巨像
        {5600,30,23,1.80f,29,1.40f} // 燼冠紅龍，數值獨立於第二關倍率
    };
    int shopPage; // 0 商品、1 元素、2 卡牌、3 進階、4 鍛造
    int drops[EnemyCount] = {10, 10, 15, 20, 45};
    float eliteEnrageThreshold = 0.5f;

    // ---------- 2. 本局資料：沿用原專案的結構 ----------
    static const int EvolutionPhase=8;
    int evolution[4], evolving, returnPhase;
    float sparkClock, frostClock, reserve, wallClock, sparkFlash;
    int sparkTarget;
    int thunderHits = 0;
    float thunderFlash = 0, thunderX = 0, thunderY = 0;
    bool thunderCritical = false;
    enum DamageSource { Strike, Electric, Periodic, Blast, Extra, OtherDot, Sources };
    double dealt[Sources], absorbed;
    float biggest;
    int workshopBuff;
    int pendingChoices;
    int kills;
    int lightningStacks;
    int frostStacks;
    int darkStacks;
    int pendingDark;
    bool moving=false, zoneHit=false;
    float goalX=0,goalY=0,clickFlash=0;
    float zoneWait=0,zoneLeft=0,zoneFlash=0,zoneDuration=0;
    float zoneX=0,zoneY=0,endX=0,endY=0,zoneRadius=0;
    int zoneKind=0;

    float darkCooldown = 0;           // 所有待爆黑球共用戰鬥冷卻
    int offeredCards[3];
    int cardCopies[CardCount + 1];       // 1 到 24 對應卡牌；第 0 格保留不用
    int bonusShieldCharges;
    int echoChoicesRemaining;
    float darkCharge;
    bool openingChoice;
    bool paused;
    int phase;                          // 0 戰鬥、1 選卡、2 通關、3 失敗、4 商店、5 遺物、6 隨機事件、8 進化、9 難度、10 敵人退場
    float elapsed;
    double eliteTime = 0;
    int elite_guard_duration() const;
    int elite_guard_seconds() const;
    float elite_floor() const;
    double bossTime = 0;
    float boss_floor() const;
    int guard_seconds() const;
    float bullet_damage(int i) const;
    int approachTarget;                 // 持續鎖定的敵人索引，-1 代表尚無目標

    // 顯示特效與攻擊冷卻；Form1 可直接讀取，不需要新角色類別。
    float attackFlash;
    float darkFlash, blastX, blastY;
    float blastLoss[EnemyCount], hitX[EnemyCount], hitY[EnemyCount];
    int shadowPressure;

    float frostFlash;
    float impactFlash;
    int lastTarget;
    float playerAttackCooldown;

    // 可閃避的敵彈；命中由 update 結算，Paint 只負責繪圖。
    static const int BarrageSlots = 96;
    BarrageBolt barrage[BarrageSlots] = {};
    float contactWait=0, contactFlash=0, contactLoss=0, contactBlock=0;

    struct Dot
    {
        bool poison;
        float damageLeft;
        int source;
        float secondsLeft;
        bool active;
    };
    Dot dots[EnemyCount][DotSlots];

    GameSession() { initialize(); }

private:
    unsigned randomState;
    // ---------- 關後事件：不消耗敵人、選牌或遺物的亂數 ----------
    int resolveDepth;
    bool offersReady;
    int waveIndex;
    bool spawned[EnemyCount];

public:

    // Cards.cpp
    void proc(int id);
    bool exhausted(int id) const;
    bool card_eligible(int id) const;
    static int card_orb_count(int id);
    static int card_orb(int id, int index);
    bool choose_offer(int slot);
    bool choose_card(int id);

    // Boss.cpp
    float castLength() const;
    bool follow_danger() const;
    void follow_step(float dt);
    float dangerRadius() const;
    float safeCore() const;
    int reachedPhase = 1;             // 白龍回血後保留已進入的階段
    int dragon_phase() const;
    int dragonCastPhase = 1;            // 鎖定預警開始時的範圍
    float halfAngle() const;
    bool danger_here() const;
    void begin_cast();
    EnemyType dragon_stats(int id) const;

    // Adventure.cpp
    float challenge() const;
    float health_scale() const;
    void start_adventure(unsigned seed);
    void difficulty_menu(unsigned seed);
    bool choose_difficulty(int slot);
    void initialize(unsigned seed = 17);
    bool boss_stage() const;
    bool is_boss(int i) const;
    int wave_number() const;
    int wave_enemy_count() const;
    int stage_enemy_count() const;
    int stage_wave_count() const;

    // Movement.cpp
    bool move_to(float x,float y);
    float enemy_distance(int i) const;
    float common_range() const;

    // Orbs.cpp
    int preview_level(int id,int kind) const;
    float frost_rate() const;
    float frost_rate_for(int level) const;
    float frost_limit() const;
    int poison_stacks(int i) const;
    bool has_dot(int target) const;
    float lightning_bonus(int i) const;
    int count_orbs(int kind) const;
    double total_damage() const;
    int stacks(int kind) const;
    void check_evolution();
    bool evolve(int slot);
    int frost_lightning_level() const;
    int lightning_dark_level() const;
    int frost_dark_level() const;
    float pact_max_hp() const;
    float current_max_hp() const;
    float frost_gain() const;
    float effective_lightning_radius() const;
    int active_pairs() const;
    int resonance_progress() const;
    float elemental_damage_multiplier() const;
    float effective_lightning_dps() const;
    float effective_dot_ratio() const;
    float effective_dark_damage() const;
    float execute_threshold() const;
    int dark_targets() const;
    bool can_trigger_dark() const;
    void channel_orb(int kind);
    bool trigger_dark();

    // Projectiles.cpp
    float touch_radius(int i) const;

    // Relics.cpp
    static int relic_tier(int id);
    int legend_chance() const;
    bool has_relic(int id) const;
    bool choose_relic(int slot);
    bool rainbow_active() const;

    // ShopFlow.cpp
    void stock_extras();
    void open_extras();
    void forge(int id);
    bool extra_available(int i) const;
    bool extra_buy(int slot);
    bool can_buy(int slot) const;
    bool shop_select(int slot);
    bool exit_store();
    bool leave_shop();

    // Enemies.cpp
    int wave_alive_count() const;
    bool enemy_spawned(int i) const;
    int enemy_kind(int i) const;
    bool is_elite(int i) const;
    float enemy_max_hp(int i) const;
    float base_enemy_max_hp(int i) const;
    float enemy_speed(int i) const;
    bool enemy_enraged(int i) const;
    float shot_interval_scale() const;
    float shot_damage_scale() const;
    float cadence(int i) const;
    float base_cadence(int i) const;
    int partner(int i) const;
    bool guarded(int i) const;
    static const int EmberRadius = 72;
    static const int ClawRange = 110;
    static const int GroundRange = 100;
    float enemy_shot_damage(int i) const;
    float base_enemy_shot_damage(int i) const;
    float shot_bonus() const;

    // Battle.cpp
    void update(float dt = 0.05f);

    // Damage.cpp
    void hit_enemy(int i, float damage, bool normal = false);

    // Events.cpp
    bool can_choose_event(int slot) const;
    bool choose_event(int slot);

private:

    // Relics.cpp
    int relic_roll(int limit);
    void offer_relics();
    bool can_add_relic(int id) const;
    void add_relic(int id);

    // Enemies.cpp
    void draw_pair(int pool[], int count, int* out);
    void draw_rosters();
    void prepare_enemies();
    bool alive(int i) const;
    void spawn_next_wave();
    void record_enemy_death(int i, bool fromDot = false);
    void enemy_turn(float dt);
    bool inside_zone() const;
    void elite_step(float dt);

    // Cards.cpp
    void apply_card(int id);
    void clear_offers();
    void make_offers();
    void heal_after_choice();

    // Events.cpp
    int event_roll(int limit);
    void clear_event();
    void prepare_event();

    // ShopFlow.cpp
    bool can_forge(int id) const;
    int other_shop_card();

    // Damage.cpp
    void subtract_hp(int i, float damage, int source);
    void after_shot(int i);
    void damage_enemy(int i, float damage, bool normal, bool fromDot, int source=Electric);
    void clear_dots(int i);
    void add_dot(int i, float damage, float duration, int source=OtherDot, bool poison=false);
    void update_dots(float dt);

    // Adventure.cpp
    static float smaller(float a, float b);
    static float bigger(float a, float b);
    static float bounded(float value, float minimum, float maximum);
    static float distance(const position& a, const position& b);
    void refresh_phase();

    // Orbs.cpp
    int fusion_level(int a, int b) const;
    void passive_step(float dt);
    void evoke_orb(int kind);
    float dark_damage_for(int i, float damage) const;

    // Battle.cpp
    void update_step(float dt);

    // Boss.cpp
    void update_breath(float dt);
    void finish_breath();

    // Projectiles.cpp
    void fire_elite(int i,float damage);
    void fire_pattern(int i,float damage);
    void fire_barrage(float damage);
    void move_barrage(float dt, const position& previous);
    void fire_volley(int enemyIndex);
    void contact_step(float dt);
    void receive_hit(float amount,int style,bool contact);

    // Movement.cpp

    void update_approach_target();
    void manual_step(float dt);
};
