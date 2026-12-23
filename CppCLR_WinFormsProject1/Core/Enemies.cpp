#include "../GameSession.h"

void GameSession::draw_pair(int pool[], int count, int* out)
{
    int pick = int(random_unit() * count);
    out[0] = pool[pick];
    pool[pick] = pool[count - 1];
    out[1] = pool[int(random_unit() * (count - 1))];
}

void GameSession::draw_rosters()
{
    // 同一輪兩關使用不同精英。
    int bosses[] = {3,8,9};
    int selected[2];
    for (int n = 0; n < 3; ++n) random_unit();
    draw_pair(bosses,3,selected);
    for (int n = 0; n < 2; ++n)
    {
        int easy[] = {0,4,5};
        int middle[] = {1,2,6,7};
        draw_pair(easy,3,roster[n]);
        draw_pair(middle,4,roster[n]+2);
        roster[n][4] = selected[n];
    }
}

void GameSession::prepare_enemies()
{
    for(auto& bolt : barrage) bolt.volley=0;
    for (float& left : deathLeft) left = 0;
    enemies.reset(boss_stage() ? dragon : -1);
    followFlash=0;
    relicHits[15]=0;
    thunderFlash=0;
    eliteTime=0;
    bossTime=0;
    reachedPhase=dragonCastPhase=1;followLeft=0;secondCast=false;fireTicks=0;
    moving=false;
    clickFlash=zoneLeft=zoneFlash=0;
    contactWait=contactFlash=contactLoss=contactBlock=0;
    zoneWait=1.0f;
    zoneKind=0;
    zoneHit=false;
    marks=0;
    breathWait = breathDelay = 5.0f;
    breathLeft = breathDamage = breathFlash = 0;
    breathsCast = 0;
    dodges=0; avoided=false;
    for (int i = 0; i < EnemyCount; ++i)
    {
        float angle = i * 6.28318530718f / EnemyCount + random_unit() * 0.35f;
        float radius = 165.0f + random_unit() * 90.0f;
        enemies[i].pos.X = bounded(player.pos.X + std::cos(angle) * radius, 26, ArenaWidth - 26.0f);
        enemies[i].pos.Y = bounded(player.pos.Y + std::sin(angle) * radius, 26, ArenaHeight - 26.0f);
        enemies[i].point.HP = enemy_max_hp(i);
        spawned[i] = boss_stage() ? i == 0 : (i < 2);
        if (is_boss(i))
        {
            enemies[i].pos.X = player.pos.X + 190.0f;
            enemies[i].pos.Y = player.pos.Y;
        }
        enemies[i].enable = spawned[i];
        enemies[i].V.Vx = 0;
        enemies[i].V.Vy = 0;
        enemies[i].nextShot = (1.3f+0.25f*(i%2))/challenge();
        enemies[i].wanderTime = 0;
        enemies[i].hitFlash = 0;
        clear_dots(i);
    }
}

int GameSession::wave_alive_count() const
{
    int count = 0;
    int first = waveIndex * 2;
    for (int i = first; i < first + wave_enemy_count(); ++i)
        if (alive(i)) ++count;
    return count;
}

bool GameSession::enemy_spawned(int i) const
{
    return i >= 0 && i < EnemyCount && spawned[i];
}

int GameSession::enemy_kind(int i) const
{
    if (i < 0 || i >= stage_enemy_count()) return -1;
    if (is_boss(i)) return BossKind;
    return roster[stage-1][i];
}

bool GameSession::is_elite(int i) const
{
    return !boss_stage() && i == 4;
}

float GameSession::enemy_max_hp(int i) const
{
    return base_enemy_max_hp(i)*health_scale();
}

float GameSession::base_enemy_max_hp(int i) const
{
    if (i < 0 || i >= stage_enemy_count()) return 0;
    if (is_boss(i)){
        // 普通模式目標生命，困難模式仍由 health_scale 統一調整。
        float scale=dragon==Ember ? 1.20f : dragon==Glacier ? 0.90f : 0.94f;
        return std::round(dragon_stats(dragon).hp*scale);
    }
    {
        int kind = enemy_kind(i);
        if (kind < 0 || kind >= BossKind) return 0;
        return types[kind].hp * (stage == 2 ? secondHpFactor : 1.0f) * (is_elite(i)?(stage==2?1.38f:1.30f):1.0f);
    }
}

float GameSession::enemy_speed(int i) const
{
    if (i < 0 || i >= stage_enemy_count()) return 0;
    if (is_boss(i) && breathLeft > 0) return 0;
    if (is_boss(i)) return dragon_stats(dragon).speed;
    return types[enemy_kind(i)].speed;
}

bool GameSession::enemy_enraged(int i) const
{
    if(is_boss(i)) return alive(i) && dragon_phase()>=2;
    return (is_elite(i) || is_boss(i)) && alive(i) &&
        enemies[i].point.HP <= enemy_max_hp(i) * eliteEnrageThreshold;
}

float GameSession::shot_interval_scale() const
{
    return (stage==2 ? 0.85f : 1.0f)/challenge();
}

float GameSession::shot_damage_scale() const
{
    return challenge()*(stage==2 ? 1.20f : 1.0f);
}

float GameSession::cadence(int i) const
{
    return base_cadence(i)*shot_interval_scale();
}

float GameSession::base_cadence(int i) const
{
    int k=enemy_kind(i);
    if(k<0) return 0;
    if(k==1 && enemies[i].shotsFired%2) return 0.45f;
    if(k==5 && enemies[i].sprouted) return 2.2f;
    EnemyType t=is_boss(i)?dragon_stats(dragon):types[k];
    return enemy_enraged(i)?t.rageInterval:t.interval;
}

// 兩隻一組，夥伴死亡、下一波尚未出場或單獨戰鬥時不連動。
int GameSession::partner(int i) const
{
    if(boss_stage() || i<0 || i>=4) return -1;
    int mate=i^1;
    return alive(mate)?mate:-1;
}

bool GameSession::guarded(int i) const
{
    int mate=partner(i);
    return mate>=0 && enemy_kind(mate)==2 && enemies[mate].shellBlocks<3;
}

float GameSession::enemy_shot_damage(int i) const
{
    return base_enemy_shot_damage(i)*shot_damage_scale();
}

float GameSession::base_enemy_shot_damage(int i) const
{
    if (i < 0 || i >= stage_enemy_count()) return 0;
    int kind = enemy_kind(i);
    if (kind < 0) return 0;
    EnemyType t = is_boss(i) ? dragon_stats(dragon) : types[kind];
    float hit = enemy_enraged(i) ? t.rageDamage : t.damage;
    if (kind == 9 && enemies[i].shotsFired % 3 == 2) hit += 5;
    if (kind==2 && enemies[i].shotsFired==0) hit+=3;
    if (kind==3 && enemies[i].shotsFired%3==2) hit+=2;
    if (kind==1 && enemies[i].shotsFired%2==1 && enemy_distance(i)<=ClawRange) hit+=2;
    if (kind == 6 && enemies[i].shotsFired % 3 == 2 &&
        (enemy_distance(i)>GroundRange)) hit += 3;
    if (kind == 7 && enemies[i].point.HP <= enemy_max_hp(i)*0.5f) hit -= 2;
    return hit + shot_bonus() + (is_boss(i)?(dragon==Ember?2:8):0);
}

float GameSession::shot_bonus() const
{
    return (stage == 2 ? secondShotBonus : 0) + (has_relic(12) ? 2 : 0);
}

bool GameSession::alive(int i) const
{
    return enemy_spawned(i) && enemies[i].enable && enemies[i].point.HP > 0;
}

void GameSession::spawn_next_wave()
{
    if (waveIndex + 1 >= stage_wave_count()) return;
    ++waveIndex;
    if(waveIndex==2) eliteTime=0;
    moving=false; clickFlash=0;
    breakUsed = false;
    player.add_armor(6 * cardCopies[12]); proc(12);
    int first = waveIndex * 2;
    for (int n = 0; n < wave_enemy_count(); ++n)
    {
        int i = first + n;
        float angle = random_unit() * 6.28318530718f;
        if (n == 1) angle += 2.5f;
        float radius = 180.0f + random_unit() * 70.0f;
        enemies[i].pos.X = bounded(player.pos.X + std::cos(angle) * radius, 26, ArenaWidth - 26.0f);
        enemies[i].pos.Y = bounded(player.pos.Y + std::sin(angle) * radius, 26, ArenaHeight - 26.0f);
        enemies[i].point.HP = enemy_max_hp(i);
        enemies[i].V.Vx = 0;
        enemies[i].V.Vy = 0;
        enemies[i].nextShot = (1.3f+0.25f*(i%2))/challenge();
        enemies[i].wanderTime = 0;
        enemies[i].hitFlash = 0;
        clear_dots(i);
        spawned[i] = true;
        enemies[i].enable = true;
    }
    // 不清除前一波已發射的彈幕，也不重設角色的攻擊冷卻。
}

float GameSession::death_duration(int i) const
{
    return is_boss(i) ? 1.0f : is_elite(i) ? 0.85f : 0.65f;
}

void GameSession::record_enemy_death(int i, bool fromDot)
{
    if (!enemies[i].enable) return;
    int mate=partner(i);
    if(mate>=0 && enemy_kind(mate)==4){
        enemies[mate].nextShot=smaller(enemies[mate].nextShot,0.35f);
        enemies[mate].traitFlash=0.8f;
    }
    enemies[i].emberWait=0;
    deathLeft[i] = death_duration(i);
    enemies[i].enable = false;
    if(is_boss(i)) followLeft=0;
    for(auto& bolt : barrage) if(bolt.owner==i) bolt.volley=0;
    if(is_elite(i)) zoneKind=0;
    if (i == approachTarget) { update_approach_target(); }
    clear_dots(i);
    ++kills;
    // 每波清場後選卡，最終首領直接結算。
    if (!boss_stage() && wave_alive_count()==0)
        ++pendingChoices;
    if (!is_boss(i)) player.earn(drops[i]);
    if (is_boss(i)) breathLeft = 0; // 首領倒下時取消蓄力。
    if (cardCopies[17] && health()<current_max_hp()) {proc(17); player.heal(4 * cardCopies[17], current_max_hp());}
    if (fromDot) {player.add_armor(8.0f * cardCopies[5]); proc(5);}
    refresh_phase();
}

void GameSession::enemy_turn(float dt)
{
    for(int i=0;i<EnemyCount;i++)
    {
        if(!alive(i) || (is_boss(i) && breathLeft>0)) continue;
        enemies[i].nextShot-=dt*(evolution[2]==1 && armor()>0?0.75f:1.0f);
        if(enemies[i].nextShot>0.00001f) continue;
        fire_volley(i);
        after_shot(i);
        enemies[i].nextShot=cadence(i);
        // 影印由影龍自己射擊累積，玩家出手不會引發攻擊。
        if(is_boss(i) && dragon==Eclipse && followLeft<=0 && ++marks>=3){
            marks=0;
            breathLeft=castLength();
            begin_cast();
            breathDamage=3*((enemy_enraged(i)?28.0f:22.0f)+2*shadowPressure+shot_bonus());
        }
        if(is_boss(i) && dragon==Glacier && enemies[i].shotsFired%3==0)
        {
            breathLeft=breathWindow;
            begin_cast();
            breathDamage=0;
        }
    }
}

// 圓形技能只驗收落點。狼王的危險區是兩端帶半圓的線段。
bool GameSession::inside_zone() const
{
    float x=endX-zoneX,y=endY-zoneY;
    float dx=player.pos.X-zoneX,dy=player.pos.Y-zoneY;
    float len=x*x+y*y;
    float t=len>0.001f?bounded((dx*x+dy*y)/len,0,1):0;
    dx-=t*x; dy-=t*y;
    return dx*dx+dy*dy<=zoneRadius*zoneRadius;
}

void GameSession::elite_step(float dt)
{
    eliteTime+=dt;
    if(zoneFlash>0){
        zoneFlash=bigger(0,zoneFlash-dt);
        if(zoneKind==8){
            float u=bounded((0.60f-zoneFlash)/0.20f,0,1);
            enemies[4].pos.X=zoneX+(endX-zoneX)*u;
            enemies[4].pos.Y=zoneY+(endY-zoneY)*u;
        }
    }
    if(zoneLeft>0){
        zoneLeft=bigger(0,zoneLeft-dt);
        if(zoneLeft>0.00001f) return;
        zoneLeft=0;
        zoneHit=inside_zone();
        if(!zoneHit && has_relic(15) && !relicHits[15]){
            relicHits[15]=1;
            ++pendingDark;
        }
        zoneFlash=0.60f;
        zoneWait=enemy_enraged(4)?3.2f:3.7f;
        // 預警消失時直接檢查範圍，沒有延遲必中彈。
        if(zoneHit) receive_hit(challenge()*((stage==1?5.0f:9.0f)+(zoneKind==9?3:0)+(has_relic(12)?2:0)),zoneKind==9?Boulder:zoneKind==8?Fang:Seal,false);
        return;
    }
    zoneWait-=dt*challenge();
    if(zoneWait>0.00001f) return;
    zoneKind=enemy_kind(4);
    zoneX=enemies[4].pos.X; zoneY=enemies[4].pos.Y;
    if(zoneKind==9){zoneX=player.pos.X; zoneY=player.pos.Y;}
    endX=zoneX; endY=zoneY;
    zoneRadius=zoneKind==3?152.0f:zoneKind==8?42.0f:86.0f;
    zoneDuration=zoneKind==3?1.55f:zoneKind==8?1.10f:1.35f;
    zoneLeft=zoneDuration;
    if(zoneKind==8){
        float dx=player.pos.X-zoneX,dy=player.pos.Y-zoneY;
        float d=std::sqrt(dx*dx+dy*dy);
        if(d<0.01f){dx=1;dy=0;d=1;}
        float reach=smaller(350.0f,d+76);
        endX=bounded(zoneX+dx*reach/d,26,ArenaWidth-26.0f);
        endY=bounded(zoneY+dy*reach/d,26,ArenaHeight-26.0f);
    }
}
