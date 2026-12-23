#include "../GameSession.h"

// normal=true 是普通攻擊；其他傷害不會再次附加 DOT。
void GameSession::hit_enemy(int i, float damage, bool normal)
{
    damage_enemy(i, damage, normal, false);
}

// 只限制過快的輸出。開場允許打掉 10%，其餘每秒再開放 3%。
int GameSession::guard_seconds() const
{
    if (!boss_stage() || bossTime >= 30.0) return 0;
    return static_cast<int>(std::ceil(30.0 - bossTime));
}

float GameSession::boss_floor() const
{
    if (!guard_seconds()) return 0;
    return bigger(1.0f, static_cast<float>(enemy_max_hp(0) * 0.03 * (30.0 - bossTime)));
}

// 精英出場時計時，先允許打掉 20%，剩餘的保護量隨戰鬥時間下降。
int GameSession::elite_guard_duration() const
{
    return stage==2 ? 10 : 8;
}

int GameSession::elite_guard_seconds() const
{
    if(!is_elite(4) || !alive(4) || eliteTime>=elite_guard_duration()) return 0;
    return static_cast<int>(std::ceil(elite_guard_duration()-eliteTime));
}

float GameSession::elite_floor() const
{
    if(!elite_guard_seconds()) return 0;
    double fraction=0.8*(1.0-eliteTime/elite_guard_duration());
    return bigger(1.0f,static_cast<float>(enemy_max_hp(4)*fraction));
}

// 直接傷害和追加傷害都走這裡，讓電圈、暗爆、冰傷同樣能觸發門檻。
void GameSession::subtract_hp(int i, float damage, int source)
{
    float oldHP = enemies[i].point.HP;
    float& hp = enemies[i].point.HP;
    float minimum = is_boss(i) ? smaller(oldHP, boss_floor()) : 0;
    if(is_elite(i)) minimum=smaller(oldHP,elite_floor());
    hp = bigger(minimum, hp - damage);
    float actual=oldHP-hp;
    dealt[source]+=actual;
    biggest=bigger(biggest,actual);
    enemies[i].hitFlash = 0.14f;
    if (hp <= 0 || is_boss(i)) return;
    int kind = enemy_kind(i);
    if ((kind == 5 || kind == 7) && oldHP > enemy_max_hp(i)*0.5f && hp <= enemy_max_hp(i)*0.5f)
    {
        if (kind == 5 && !enemies[i].sprouted)
        {
            enemies[i].sprouted = true;
            hp += enemy_max_hp(i) * 0.1f;
            int mate=partner(i);
            if(mate>=0 && enemies[mate].point.HP<enemy_max_hp(mate)){
                enemies[mate].point.HP=smaller(enemy_max_hp(mate),enemies[mate].point.HP+12);
                enemies[mate].traitFlash=0.9f;
            }
            enemies[i].skillFlash = 1.1f;
        }
        if (kind == 7){
            enemies[i].skillFlash=1.1f;
            {
                enemies[i].emberCenter=player.pos;
                enemies[i].emberWait=1.1f;
            }
        }
    }
}

// 先建立彈幕才觸發技能，遊蕩者瞬移後，已發射的彈仍從原位出發。
void GameSession::after_shot(int i)
{
    if (i < 0 || i >= EnemyCount || is_boss(i)) return;
    if (is_elite(i))
    {
        int type = enemy_kind(i);
        if (type == 3 && enemies[i].shotsFired%2 == 0) enemies[i].shellBlocks = 1;
        else if (!(type==8 && enemies[i].shotsFired%2==0) &&
                 !(type==9 && enemies[i].shotsFired%3==0)) return;
        enemies[i].skillFlash = 1.0f;
        return;
    }
    int kind = enemy_kind(i), count = enemies[i].shotsFired;
    if (kind == 0 && count == 1)
    {
        position& p = enemies[i].pos;
        enemies[i].blinkFrom = p;
        float dx = p.X - player.pos.X, dy = p.Y - player.pos.Y;
        float dist = distance(p, player.pos);
        if (dist < 0.01f) { dx = 1; dy = 0; dist = 1; }
        float sx = -dy * 95 / dist, sy = dx * 95 / dist;
        if (p.X + sx < 28 || p.X + sx > ArenaWidth - 28 ||
            p.Y + sy < 28 || p.Y + sy > ArenaHeight - 28) { sx = -sx; sy = -sy; }
        p.X = bounded(p.X + sx, 28, ArenaWidth - 28.0f);
        p.Y = bounded(p.Y + sy, 28, ArenaHeight - 28.0f);
    }
    else if (kind == 4 && count % 2 == 0)
        enemies[i].point.HP = smaller(enemy_max_hp(i), enemies[i].point.HP + 4.0f);
    else if (!(kind == 1 && count % 2 == 0) && !(kind == 6 && count % 3 == 0))
        return;
    enemies[i].skillFlash = 0.85f;
}

// 只有 DOT 的計時傷害標記 fromDot，避免電圈或雷蝕擊殺誤觸發寒流。
void GameSession::damage_enemy(int i, float damage, bool normal, bool fromDot, int source)
{
    if (!alive(i) || !std::isfinite(damage) || damage <= 0) return;
    bool hadArmor = normal && armor() > 0;
    bool pulse=false,combo=false,pursuit=false;
    float bonus = 0;
    if (normal)
    {
        // 累計的是玩家的普攻次數。換目標保留進度，補刀時不空放。
        if(evolution[1]==1 && thunderHits<3) ++thunderHits;
        if (has_relic(17)) damage *= 0.8f;
        if (has_relic(18)) damage *= 1.35f;
        if (has_relic(13) && hadArmor) bonus+=3;
        if (cardCopies[23] && ++comboHits==5)
        {
            comboHits=0;combo=true;
            bonus+=cardCopies[23]*(has_dot(i)?18:9);
        }
        if (cardCopies[11] && ++pulseHits >= 3)
        {
            pulseHits = 0;pulse=true;
            bonus += 9 * cardCopies[11];
        }
        if (cardCopies[13] && darkStacks > 0 && ++darkHits >= 6)
        {
            darkHits = 0;
            proc(13);pendingDark += cardCopies[13]; // 追加暗爆，不改變元素等級
        }
        if (cardCopies[14] && has_dot(i)) {pursuit=true;bonus += 4 * cardCopies[14];}
        if (has_relic(4) && ++relicHits[4] == 4)
        {
            relicHits[4]=0;
            player.add_armor(2);
        }
        if (has_relic(7))
        {
            damage += storedPain;
            storedPain = 0;
        }
        // 先檢查舊狀態，每次普攻只增加一份獨立毒傷。
        if (has_relic(8))
            add_dot(i,(has_dot(i)?6.0f:4.0f)*elemental_damage_multiplier(),3.0f,OtherDot,true);
        if (has_relic(12)) damage *= 1.5f;
        if (is_elite(i) || is_boss(i)) {proc(15);damage *= 1.0f + 0.35f * cardCopies[15];}
        if(guarded(i)) damage*=0.8f;
        if(enemy_kind(i)==0 && enemies[i].skillFlash>0) damage*=0.5f;
        if (enemy_kind(i) == 3 && enemies[i].shellBlocks > 0)
        {
            --enemies[i].shellBlocks;
            damage *= 0.5f;
            enemies[i].skillFlash = 0.6f;
        }
        if (enemy_kind(i) == 2 && enemies[i].shellBlocks < 3)
        {
            ++enemies[i].shellBlocks;
            damage *= 0.60f;
            enemies[i].skillFlash = 0.65f;
        }
    }
    // 冰甲只抵擋普攻主傷害，蓄力時所有來源都能打出弱點傷害。
    if (is_boss(i) && dragon == Glacier)
    {
        if (breathLeft > 0) damage *= 1.5f;
        else if (normal) damage *= 0.65f;
    }
    subtract_hp(i, damage, normal?Strike:source);
    if (!alive(i))
    {
        record_enemy_death(i, fromDot);
        return;
    }
    if (hadArmor && dotRatio > 0) {proc(20);add_dot(i, damage * effective_dot_ratio(), dotDuration, Periodic);}
    // 追加傷害不再觸發普攻效果。
    float extraDamage = normal ? (bonus + fusionAttackDamage * lightning_dark_level()) * elemental_damage_multiplier() : 0;
    if (alive(i) && std::isfinite(extraDamage) && extraDamage > 0)
    {
        if (is_boss(i) && dragon == Glacier && breathLeft > 0) extraDamage *= 1.5f;
        if(combo) proc(23);
        if(pulse) proc(11);
        if(pursuit) proc(14);
        subtract_hp(i, extraDamage, Extra);
        if (!alive(i))
        {
            record_enemy_death(i);
            return;
        }
    }
    if(normal && evolution[1]==1 && thunderHits==3 && alive(i)){
        thunderHits=0;
        thunderCritical=(is_elite(i) && zoneLeft>0) || (is_boss(i) && breathLeft>0);
        thunderX=enemies[i].pos.X; thunderY=enemies[i].pos.Y;
        thunderFlash=0.36f;
        float strike=effective_lightning_dps()*(thunderCritical?1.50f:0.75f)*lightning_bonus(i);
        // 元素傷害走原有的限傷和擊殺判定，不會再次計入普攻。
        damage_enemy(i,strike,false,false,Electric);
        return;
    }
    refresh_phase();
}

void GameSession::clear_dots(int i)
{
    for (int j = 0; j < DotSlots; ++j)
    {
        dots[i][j].source = OtherDot;
        dots[i][j].damageLeft = 0;
        dots[i][j].secondsLeft = 0;
        dots[i][j].active = false;
    }
}

int GameSession::poison_stacks(int i) const
{
    if(i<0 || i>=EnemyCount || !alive(i)) return 0;
    int count=0;
    for(const auto& effect:dots[i]) if(effect.active && effect.poison) ++count;
    return count;
}

void GameSession::add_dot(int i, float damage, float duration, int source, bool poison)
{
    if (damage <= 0) return;
    int slot = -1;
    for (int j = 0; j < DotSlots; ++j)
    {
        if (!dots[i][j].active) { slot = j; break; }
    }
    if (slot >= 0)
    {
        dots[i][slot].poison=poison;
        dots[i][slot].source=source;
        dots[i][slot].damageLeft = damage;
        dots[i][slot].secondsLeft = bigger(0.001f, duration);
        dots[i][slot].active = true;
    }
    else
    {
        // 32 格都用完時，把傷害合併進最後一格；保留總傷害，不丟棄新效果。
        dots[i][DotSlots - 1].damageLeft += damage;
        dots[i][DotSlots - 1].secondsLeft = bigger(dots[i][DotSlots - 1].secondsLeft, bigger(0.001f, duration));
    }
}

void GameSession::update_dots(float dt)
{
    for (int i = 0; i < EnemyCount; ++i)
    {
        if (!alive(i)) continue;
        for (int j = DotSlots - 1; j >= 0; --j)
        {
            if (!dots[i][j].active) continue;
            float seconds = smaller(dt, bigger(0, dots[i][j].secondsLeft));
            float damage = dots[i][j].secondsLeft > 0
                ? dots[i][j].damageLeft * seconds / dots[i][j].secondsLeft : dots[i][j].damageLeft;
            dots[i][j].secondsLeft = bigger(0, dots[i][j].secondsLeft - seconds);
            dots[i][j].damageLeft = bigger(0, dots[i][j].damageLeft - damage);
            damage_enemy(i, damage, false, true, dots[i][j].source);
            if (!alive(i)) break;       // 擊殺時已清空這隻怪物的 DOT
            if (dots[i][j].secondsLeft <= 0.00001f || dots[i][j].damageLeft <= 0.00001f)
                dots[i][j].active = false;
        }
        if (phase != 0) return;
    }
}
