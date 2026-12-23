#pragma once
#include "../data_format.h"

class GameSession;

class Enemy
{
protected:
    float radius;
    explicit Enemy(float size) : radius(size) {}
public:
    int shotsFired = 0, shellBlocks = 0;
    float nextShot = 0, wanderTime = 0;
    float hitFlash = 0, skillFlash = 0;
    float traitFlash = 0;
    float emberWait = 0;
    position emberCenter = {};
    bool sprouted = false;
    position pos = {};
    position blinkFrom = {}; // 迷蹤殘影的起點
    vxy V = {};
    points point = {};
    bool enable = true;
    Enemy() : Enemy(35) {}
    virtual ~Enemy() = default;
    float touch_radius() const { return radius; }
    virtual void move(GameSession& game, int i, float dt);
};

class EliteEnemy : public Enemy
{
public:
    EliteEnemy() : Enemy(41) {}
    void move(GameSession& game, int i, float dt) override;
};

class Boss : public Enemy
{
protected:
    virtual void fly(const GameSession& game, float dt, float distance, float dx, float dy) = 0;
    void steer(float dt, float dx, float dy, float toward, float side);
public:
    Boss() : Enemy(54) {}
    void move(GameSession& game, int i, float dt) override;
};

class EmberDragon : public Boss
{
    void fly(const GameSession&, float dt, float distance, float dx, float dy) override;
};

class GlacierDragon : public Boss
{
    void fly(const GameSession&, float dt, float distance, float dx, float dy) override;
};

class EclipseDragon : public Boss
{
    void fly(const GameSession&, float dt, float distance, float dx, float dy) override;
};

// 依關卡選擇實際物件。陣列和衍生類別都由隊伍持有，複製整局時不共用指標。
class EnemyTeam
{
    Enemy regular[5];
    EliteEnemy elite;
    EmberDragon ember;
    GlacierDragon glacier;
    EclipseDragon eclipse;
    int dragonId = -1;
public:
    void reset(int bossId);
    Enemy& operator[](int i);
    const Enemy& operator[](int i) const;
};
