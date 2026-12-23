#include "../GameSession.h"

// ---------- 4. Timer 更新：選卡、暫停、通關、失敗都不推進時間 ----------
void GameSession::update(float dt)
{
    if (paused || !std::isfinite(dt) || dt <= 0) return;
    if (phase == DeathPhase)
    {
        // 只推進畫面，不計戰鬥時間、冷卻或碰撞。
        darkFlash = bigger(0, darkFlash-dt);
        attackFlash = bigger(0, attackFlash-dt);
        thunderFlash = bigger(0, thunderFlash-dt);
        sparkFlash = bigger(0, sparkFlash-dt);
        contactFlash = bigger(0, contactFlash-dt);
        impactFlash = bigger(0, impactFlash-dt);
        bool waiting = false;
        for (float& left : deathLeft)
        {
            left = bigger(0, left-dt);
            if (left > 0.00001f) waiting = true;
            else left = 0;
        }
        if (!waiting) refresh_phase();
        return;
    }
    if (phase != 0) return;
    // 用較高精度拆長時間，以免 7.5 秒的最後一步因累積誤差漏掉龍息。
    double remaining = dt;
    while (remaining > 0.000001f && phase == 0 && !paused)
    {
        float step = remaining > 0.05 ? 0.05f : static_cast<float>(remaining);
        update_step(step);
        remaining -= step;
    }
}

void GameSession::update_step(float dt)
{
    for (float& left : deathLeft) left = bigger(0, left-dt);
    elapsed += dt;
    if (boss_stage() && alive(0)) bossTime += dt;
    if (darkCooldown > 0) {
        darkCooldown -= dt;
        if (darkCooldown < 0.00001f) darkCooldown = 0;
    }
    attackFlash = bigger(0, attackFlash - dt);
    darkFlash = bigger(0, darkFlash - dt);
    frostFlash = bigger(0, frostFlash - dt);
    impactFlash = bigger(0, impactFlash - dt);
    followFlash = bigger(0,followFlash-dt);
    breathFlash = bigger(0, breathFlash - dt);
    playerAttackCooldown = bigger(0, playerAttackCooldown - dt);
    for (int i = 0; i < EnemyCount; ++i)
    {
        enemies[i].hitFlash = bigger(0, enemies[i].hitFlash - dt);
        enemies[i].traitFlash=bigger(0,enemies[i].traitFlash-dt);
        enemies[i].skillFlash = bigger(0, enemies[i].skillFlash - dt);
    }

    update_approach_target();
    for (int i = 0; i < EnemyCount; ++i)
        if (alive(i)) enemies[i].move(*this, i, dt);
    if (boss_stage() && alive(0))
    {
        // 保留龍翼與進度環的空間，戰鬥座標與繪圖座標一致。
        enemies[0].pos.X = bounded(enemies[0].pos.X, 74, ArenaWidth - 74.0f);
        enemies[0].pos.Y = bounded(enemies[0].pos.Y, 74, ArenaHeight - 74.0f);
    }

    position previousPlayer=player.pos;
    manual_step(dt);
    if(is_elite(4) && alive(4)) elite_step(dt);
    if(phase!=0) return;
    if(hard && boss_stage()) follow_step(dt);
    if(phase!=0) return;
    // 裂殼預警固定在觸發點，走出範圍或提前擊殺即可避開。
    if(!boss_stage()){
        for(int i=0;i<4;i++){
            Enemy& e=enemies[i];
            if(!alive(i) || e.emberWait<=0) continue;
            e.emberWait=bigger(0,e.emberWait-dt);
            if(e.emberWait<=0.00001f){
                e.emberWait=0;
                if(distance(player.pos,e.emberCenter)<=EmberRadius)
                    receive_hit(6*challenge(),Flame,false);
                if(phase!=0) return;
            }
        }
    }
    contact_step(dt);
    if(phase!=0) return;
    move_barrage(dt,previousPlayer);
    if(phase!=0) return;
    if (pendingDark > 0 && cardCopies[3] > 0)
        darkCharge = smaller(8.0f * cardCopies[3], darkCharge + 2.0f * cardCopies[3] * dt);
    passive_step(dt);
    if(phase!=0) return;
    update_dots(dt);
    if (phase != 0) return;
    if (lightningStacks > 0)
    {
        ++resolveDepth;
        bool damagedEnemy = false;
        float damage = effective_lightning_dps() * dt;
        for (int i = 0; i < EnemyCount; ++i)
        {
            if (alive(i) && enemy_distance(i) <= effective_lightning_radius() && damage > 0)
            {
                float previousHP = enemies[i].point.HP;
                hit_enemy(i, damage * lightning_bonus(i));
                if (enemies[i].point.HP < previousHP) damagedEnemy = true;
            }
        }

        // 霜電：每一步只補一次護甲，不隨命中敵人數倍增；沒有實際傷害就不補。
        // 先補甲再更新選卡/勝敗，讓這一步的電圈傷害與回甲一起結算。
        int fusionLevel = frost_lightning_level();
        float armorCap = frost_limit();
        if (damagedEnemy && fusionLevel > 0 && fusionArmorRegen > 0 && armor() < armorCap)
            player.set_armor(smaller(armorCap, armor() + frost_rate() * dt));
        --resolveDepth;
        refresh_phase();
    }
    if (phase != 0) return;
    if (playerAttackCooldown <= 0 && attackRange > 0 &&
        alive(approachTarget) && enemy_distance(approachTarget) <= attackRange)
    {
        playerAttackCooldown = bigger(0.001f, attackInterval);
        attackFlash = 0.16f;
        lastTarget = approachTarget;
        hit_enemy(lastTarget, attackDamage, true);
    }
    // 首領仍存活時，依角色移動後的位置結算技能。
    if(phase==0) enemy_turn(dt);
    if (phase == 0 && boss_stage() && alive(0) && (dragon==Ember || breathLeft>0)) update_breath(dt);
    refresh_phase();
}
