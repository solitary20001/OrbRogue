#include "../GameSession.h"

float GameSession::castLength() const
{
    return dragon==Eclipse?1.25f:breathWindow;
}

bool GameSession::follow_danger() const
{
    float x=player.pos.X-followX,y=player.pos.Y-followY;
    if(dragon==Eclipse) return std::fabs(x+y)<=45*1.41421356f || std::fabs(x-y)<=45*1.41421356f;
    float d=std::sqrt(x*x+y*y);
    if(dragon==Glacier) return d<=135;
    return d<=dangerRadius() && x*std::cos(followAngle)+y*std::sin(followAngle)>=d*std::cos(halfAngle()*0.01745329252f);
}

void GameSession::follow_step(float dt)
{
    if(followLeft<=0)return;
    if(!alive(0)){followLeft=0;return;}
    followLeft=bigger(0,followLeft-dt);
    if(dragon!=Ember && followLeft<=0.0001f) followFlash=0.45f;
    if(dragon==Ember){
        if(followLeft<=2.4f-0.6f*(fireTicks+1)+0.0001f){
            ++fireTicks;
            if(follow_danger()) receive_hit(5,Flame,false);
        }
    }else if(followLeft<=0.0001f && follow_danger()){
        receive_hit(dragon==Glacier?17.0f:20.0f,dragon==Glacier?Crystal:Shadow,false);
    }
    if(followLeft<0.0001f) followLeft=0;
}

int GameSession::dragon_phase() const
{
    if (!boss_stage()) return 1;
    float hp = enemies[0].point.HP, maximum = enemy_max_hp(0);
    if (reachedPhase==3 || hp <= maximum * 0.25f) return 3;
    return reachedPhase>=2 || hp <= maximum * eliteEnrageThreshold ? 2 : 1;
}

float GameSession::dangerRadius() const
{
    if (dragon == Ember) return 330.0f + 30.0f * dragonCastPhase;
    if (dragonCastPhase==3 && dragon==Glacier) return 295.0f;
    if (dragonCastPhase==3 && dragon==Eclipse) return 56.0f;
    return dragon==Ember?330.0f:dragon==Glacier?255.0f:45.0f;
}

float GameSession::safeCore() const
{
    return dragon==Glacier && dragonCastPhase==3 ? 62.0f : 74.0f;
}

float GameSession::halfAngle() const
{
    return dragon == Ember ? 45.0f + 5.0f * dragonCastPhase : 40.0f;
}

bool GameSession::danger_here() const
{
    float dx=player.pos.X-castX,dy=player.pos.Y-castY,r=dangerRadius();
    if(dragon==Eclipse) return std::fabs(dx)<=r || std::fabs(dy)<=r;
    float d=std::sqrt(dx*dx+dy*dy);
    if(dragon==Glacier) return d>=safeCore() && d<=r;
    return d<=r && dx*std::cos(castAngle)+dy*std::sin(castAngle)>=d*std::cos(halfAngle()*0.01745329252f);
}

void GameSession::begin_cast()
{
    dragonCastPhase=dragon_phase();
    secondCast=hard && dragonCastPhase>=2;
    avoided=false;
    breathFlash=0;
    castX=dragon==Eclipse?player.pos.X:enemies[0].pos.X;
    castY=dragon==Eclipse?player.pos.Y:enemies[0].pos.Y;
    castAngle=std::atan2(player.pos.Y-castY,player.pos.X-castX);
}

GameSession::EnemyType GameSession::dragon_stats(int id) const
{
    if (id == Glacier) return EnemyType{5100,24,24,1.80f,30,1.40f};
    if (id == Eclipse) return EnemyType{4700,48,21,1.80f,25,1.40f};
    return types[BossKind];
}

void GameSession::update_breath(float dt)
{
    if (breathLeft > 0)
    {
        breathLeft = bigger(0, breathLeft - dt);
        if (breathLeft <= 0.00001f) finish_breath();
        return;
    }
    breathWait = bigger(0, breathWait - dt*challenge());
    if (breathWait > 0.00001f) return;
    breathLeft = breathWindow;
    begin_cast();
    int mode = enemy_enraged(0) ? 1 : 0;
    breathDamage = breathPower[mode] + shot_bonus();
    if(dragon==Ember) breathDamage+=smaller(22,armor()*0.30f);
}

void GameSession::finish_breath()
{
    breathLeft = 0;
    breathFlash = 1.2f;
    avoided=!danger_here();
    breathWait = breathDelay = dragon_phase()==3 ? 3.0f : enemy_enraged(0) ? 3.5f : 5.0f;
    enemies[0].wanderTime = 0;
    ++breathsCast;
    if(secondCast){
        followLeft=dragon==Ember?2.4f:dragon==Glacier?1.65f:1.10f;
        followX=castX;followY=castY;followAngle=castAngle;fireTicks=0;
    }
    if(avoided){
        ++dodges;
        shadowPressure=0;
        if(has_relic(15)){ ++pendingDark; player.add_armor(6); }
        return;
    }
    if(dragon==Eclipse && shadowPressure<3) ++shadowPressure;
    if(dragon==Glacier)
    {
        reachedPhase=dragon_phase();
        enemies[0].point.HP=smaller(enemy_max_hp(0),enemies[0].point.HP+340);
        enemies[0].nextShot=0.35f;
    }
    else receive_hit(challenge()*breathDamage,dragon==Ember?Flame:Shadow,false);
}
