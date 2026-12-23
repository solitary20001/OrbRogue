#include "../GameSession.h"

bool GameSession::move_to(float x,float y)
{
    if(paused || phase!=0 || health()<=0 ||
       !std::isfinite(x) || !std::isfinite(y) || x<0 || y<0 || x>ArenaWidth || y>ArenaHeight) return false;
    goalX=bounded(x,24,ArenaWidth-24.0f);
    goalY=bounded(y,24,ArenaHeight-24.0f);
    clickFlash=0.45f;
    moving=true;
    return true;
}

float GameSession::enemy_distance(int i) const
{
    if (i < 0 || i >= EnemyCount) return -1.0f;
    return distance(player.pos, enemies[i].pos);
}

// 測距共用實際技能半徑，尚未推出的球也預留位置，取得新層數後不用重新尋路。
float GameSession::common_range() const
{
    float radius = smaller(effective_lightning_radius(), darkRadius);
    return attackRange > 0 ? smaller(attackRange, radius) : radius;
}

void GameSession::update_approach_target()
{
    if (alive(approachTarget) && enemy_distance(approachTarget)<=attackRange) return;
    approachTarget = -1;
    float nearest = ArenaWidth + ArenaHeight;
    for (int i = 0; i < EnemyCount; ++i)
    {
        if (!alive(i)) continue;
        float dist = enemy_distance(i);
        if (dist >= nearest) continue;
        nearest = dist;
        approachTarget = i;
    }
}

void GameSession::manual_step(float dt)
{
    clickFlash=bigger(0,clickFlash-dt);
    if (!moving) { player.vel.V = 0; return; }
    float speed = playerSpeed * (120.0f / 72.0f);
    if (player.move_toward(goalX, goalY, speed, dt)) moving = false;
}
