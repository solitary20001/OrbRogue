#include "../GameSession.h"

float GameSession::touch_radius(int i) const
{
    return enemies[i].touch_radius();
}

float GameSession::bullet_damage(int i) const
{
    float hit=bigger(0,enemy_shot_damage(i));
    if(is_boss(i)) hit*=dragon==Eclipse?0.45f:0.85f;
    return hit;
}

void GameSession::fire_volley(int enemyIndex)
{
    float damage = bullet_damage(enemyIndex);
    int kind=enemy_kind(enemyIndex);
    int fired=enemies[enemyIndex].shotsFired;
    if(((kind==1 && fired%2==1 && enemy_distance(enemyIndex)<=ClawRange) ||
        (kind==6 && fired%3==2 && enemy_distance(enemyIndex)<=GroundRange)))
        enemies[enemyIndex].traitFlash=0.85f;
    ++enemies[enemyIndex].shotsFired;
    if(is_boss(enemyIndex)) fire_barrage(damage);
    else if(is_elite(enemyIndex)) fire_elite(enemyIndex,damage);
    else fire_pattern(enemyIndex,damage);
}

// 接觸冷卻全場共用，只計最高傷害。
void GameSession::contact_step(float dt)
{
    contactFlash=bigger(0,contactFlash-dt);
    contactWait=bigger(0,contactWait-dt);
    if(contactWait>0.00001f) return;
    float amount=0;
    for(int i=0;i<EnemyCount;i++){
        if(!alive(i) || enemy_distance(i)>touch_radius(i)) continue;
        if(is_elite(i) && zoneKind==8 && zoneFlash>0) continue;
        amount=bigger(amount,bullet_damage(i));
    }
    if(amount<=0) return;
    contactWait=1.5f;
    receive_hit(amount,NormalBolt,true);
}

void GameSession::receive_hit(float amount,int style,bool contact)
{
    float previousArmor = armor();
    float before = health();
    float blocked = player.take_damage(amount);
    // Demo 保住的血量不計入傷害數字與逆流石。
    if (player.demo_enabled()) amount = blocked + (before - health());
    if(contact){
        contactFlash=0.55f;
        contactBlock=blocked;
        contactLoss=amount-blocked;
    }else{
        impactStyle=style;
        if(impactFlash<=0) impactBlock=impactDamage=0;
        impactBlock+=blocked;
        impactDamage+=amount-blocked;
        impactFlash=0.48f;
    }
    absorbed+=blocked;

    if (has_relic(7))
        storedPain = smaller(12.0f, storedPain + amount - blocked * 0.5f);
    if (has_relic(1) && !breakUsed && previousArmor>0 && armor()<=0 && health()>0)
    {
        ++pendingDark;
        breakUsed = true;
    }
    // 備援不會回溯這次傷害；同一顆合併彈也只補甲一次。
    if (previousArmor > 0 && armor() <= 0 && health() > 0 && bonusShieldCharges > 0)
    {
        --bonusShieldCharges;
        if(guardUses<cardCopies[2]) {++guardUses;proc(2);}
        player.add_armor(8.0f);
    }
    if (blocked>0 && cardCopies[22] && ++blocks==3)
    {
        proc(22);blocks=0;
        player.add_armor(4*cardCopies[22]);
    }
    refresh_phase();
}

// 每輪鎖定一次方向。延遲彈也從原本的發射點起飛。
void GameSession::fire_pattern(int i,float damage)
{
    const int k=enemy_kind(i);
    if(k<0 || k>=BossKind) return;
    const int round=enemies[i].shotsFired;
    const position origin=enemies[i].pos;
    const float aim=std::atan2(player.pos.Y-origin.Y,player.pos.X-origin.X);
    const float tau=6.2831853f;
    static const int sizes[BossKind]={3,3,5,8,4,6,4,5,3,5};
    static const float speeds[BossKind]={155,212,130,156,180,134,196,150,222,140};
    int count=sizes[k];
    if(k==5 && enemies[i].sprouted) count=8;
    if(k==6 && round%3==0) count=8;
    if(k==7 && enemies[i].point.HP<=enemy_max_hp(i)*0.5f) count=7;
    int n=0;
    for(auto& b:barrage){
        if(b.volley) continue;
        float angle=aim, delay=0.25f, speed=speeds[k];
        int style=NormalBolt;
        switch(k){
        case 0: angle+=(n-1)*0.45f;delay+=n*0.12f;break; // 迷蹤掃射
        case 1: angle+=(n-1)*0.39f*(round%2?1:1.65f);style=Fang;break;
        case 2: angle+=(n-2)*0.48f;speed+=std::abs(n-2)*18;style=Boulder;break;
        case 4: angle+=(n<2?-1:1)*(n%2?0.55f:0.17f);delay+=0.14f*(n%2);break;
        case 5: angle+=tau*n/count;delay+=0.18f*(n%2);break;
        case 6: angle+=tau*(n%4)/4+(n>=4?tau/8:0);delay+=n>=4?0.32f:0;style=Spark;break;
        case 7: angle+=(n-count/2)*0.40f;delay+=0.10f*std::abs(n-count/2);style=Flame;break;
        }
        b.pos=origin;
        b.vx=speed*std::cos(angle);
        b.vy=speed*std::sin(angle);
        b.delay=delay;
        b.damage=damage;
        b.owner=i;
        b.kind=k;
        b.style=style;
        b.volley=round;
        if(++n==count) break;
    }
}

// 每輪共用發射者和輪次。先安排所有延遲彈，命中或精英死亡會一同取消。
void GameSession::fire_elite(int i,float damage)
{
    const int k=enemy_kind(i), round=enemies[i].shotsFired;
    const bool rage=enemy_enraged(i);
    const position origin=enemies[i].pos;
    const float aim=std::atan2(player.pos.Y-origin.Y,player.pos.X-origin.X);
    const int rocks=round%3==0?5:3;
    const int count=k==3?(rage?24:16):k==8?(rage || round%2==0?9:6):rocks*4;
    int n=0;
    for(auto& b:barrage){
        if(b.volley) continue;
        b=BarrageBolt();
        b.pos=origin;
        b.kind=k;b.owner=i;b.damage=damage;b.volley=round;
        float a=aim,speed=165;
        b.delay=0.30f;
        if(k==3){
            // 第二圈瞄準第一圈空隙，狂暴時第三圈回到原位。
            int wave=n/8;
            a+=(n%8)*0.78539816f+((wave+round)%2==0?0.39269908f:0);
            b.delay+=0.52f*wave;
            b.style=Seal;
        }else if(k==8){
            // 左右影分身對準起手時的位置，額外一波由本體發射。
            int wave=n/3;
            float offset=wave==2?0:((wave+round)%2?68.0f:-68.0f);
            b.pos.X=bounded(origin.X-std::sin(aim)*offset,18,ArenaWidth-18);
            b.pos.Y=bounded(origin.Y+std::cos(aim)*offset,18,ArenaHeight-18);
            a=std::atan2(player.pos.Y-b.pos.Y,player.pos.X-b.pos.X)+(n%3-1)*(wave==2?0.55f:0.37f);
            b.delay+=wave*0.32f;
            b.style=Fang;speed=224;
        }else{
            // 每組一顆母岩和三枚碎片。母岩飛 90，裂點亮起後碎片才出發。
            int part=n%4;
            a+=(n/4-rocks/2)*0.78f;
            speed=150;b.style=Boulder;
            if(part==0) b.splitRock=true;
            else{
                b.pos.X+=90*std::cos(a);b.pos.Y+=90*std::sin(a);
                if(b.pos.X<0 || b.pos.Y<0 || b.pos.X>ArenaWidth || b.pos.Y>ArenaHeight) b.volley=0;
                a+=(part-2)*0.55f;
                b.delay+=0.80f;
                speed=rage?218:187;
            }
        }
        b.vx=speed*std::cos(a);b.vy=speed*std::sin(a);
        if(++n==count) break;
    }
}

// 鎖定出手瞬間的位置，後續各波不修正方向。每輪只扣一次血。
void GameSession::fire_barrage(float damage)
{
    const position origin=enemies[0].pos;
    const float aim=std::atan2(player.pos.Y-origin.Y,player.pos.X-origin.X);
    const int round=enemies[0].shotsFired;
    const bool finale=dragon_phase()==3;
    const int count=dragon==Ember ? (finale?20:15) : dragon==Glacier ? (finale?16:10) : (finale?21:14);
    const float side=round%2?1.0f:-1.0f;
    int n=0;
    for(auto& b:barrage){
        if(b.volley) continue;
        b=BarrageBolt();
        b.pos=origin;
        b.owner=0;
        b.kind=BossKind;
        b.volley=round;
        b.damage=damage;
        if(dragon==Ember){
            // 三道火扇沿同方向掃過，相鄰兩輪的掃射方向相反。
            int wave=n/5;
            // 第三階段追加一扇，回掃原本瞄準的方向，不追蹤玩家。
            float a=wave==3 ? aim+(n%5-2)*0.73f : aim+(n%5-2)*0.60f+side*(wave-1)*0.23f;
            float speed=198.0f+wave*10;
            b.vx=speed*std::cos(a);
            b.vy=speed*std::sin(a);
            b.delay=wave==3 ? 1.36f : 0.24f+wave*0.40f;
            b.style=Flame;
        }else if(dragon==Glacier){
            // 冰晶在外圈停頓，再沿原路折返，原點附近留空。
            // 雙環相差半個扇區，第二圈穿過第一圈的空隙。
            bool outer=finale && n>=8;
            float a=aim+(finale ? (n%8)*0.78539816f+(outer?0.39269908f:0.0f) : n*0.62831853f);
            b.vx=190*std::cos(a);
            b.vy=190*std::sin(a);
            b.delay=outer?0.80f:0.25f;
            b.style=Crystal;
        }else{
            // 從空間較大的一側開啟影門，橫排與直排依次掃過。
            // 第三排沿首排方向發射，偏移半格，固定在起手時的座標。
            int row=n/7;
            bool horizontal=(row!=1)==(round%2==1);
            float lane=(n%7-3)*78.0f+(row==2?side*39.0f:0.0f);
            float x=player.pos.X, y=player.pos.Y;
            float direction=horizontal?(x<500?-1.0f:1.0f):(y<300?-1.0f:1.0f);
            b.pos.X=horizontal?x-direction*206:x+lane;
            b.pos.Y=horizontal?y+lane:y-direction*206;
            b.vx=horizontal?direction*228:0;
            b.vy=horizontal?0:direction*228;
            b.delay=0.32f+row*0.50f;
            b.style=Shadow;
            if(b.pos.X<0 || b.pos.Y<0 || b.pos.X>ArenaWidth || b.pos.Y>ArenaHeight)
                b.volley=0;
        }
        if(++n==count) break;
    }
}

void GameSession::move_barrage(float dt,const position& previous)
{
    for(auto& b : barrage){
        if(!b.volley) continue;
        float wait=smaller(dt,b.delay);
        b.delay-=wait;
        float step=dt-wait;
        if(step<=0) continue;
        bool ice=b.kind==BossKind && b.style==Crystal;
        float limit=b.returning?180.0f:228.0f;
        if(b.splitRock) step=smaller(step,(90.0f-b.travel)/150.0f);
        if(ice) step=smaller(step,(limit-b.travel)/190.0f);
        // 在相對座標上檢查整段軌跡，含玩家移動與剛結束蓄力的部分時間。
        float dx=b.pos.X-previous.X-(player.pos.X-previous.X)*wait/dt;
        float dy=b.pos.Y-previous.Y-(player.pos.Y-previous.Y)*wait/dt;
        b.pos.X+=b.vx*step;
        b.pos.Y+=b.vy*step;
        float sx=(b.vx-(player.pos.X-previous.X)/dt)*step;
        float sy=(b.vy-(player.pos.Y-previous.Y)/dt)*step;
        float t=bounded(-(dx*sx+dy*sy)/bigger(0.000001f,sx*sx+sy*sy),0,1);
        dx+=sx*t;
        dy+=sy*t;
        // 角色中心半徑 10，彈心半徑 7。尾跡沒有傷害。
        if(dx*dx+dy*dy<=17*17){
            int volley=b.volley;
            b.volley=0;
            if(b.damage>0){
                // 近身同一輪只受一次傷害，其他彈丸淡出，避免貼臉重疊。
                for(auto& other : barrage) if(other.owner==b.owner && other.volley==volley) other.volley=0;
                receive_hit(b.damage,b.style,false);
                if(phase!=0) return;
            }
        }else if(b.pos.X<0 || b.pos.Y<0 || b.pos.X>ArenaWidth || b.pos.Y>ArenaHeight) b.volley=0;
        if(b.splitRock && b.volley){
            b.travel+=150*step;
            if(b.travel>=89.999f) b.volley=0;
        }
        if(ice && b.volley){
            b.travel+=190*step;
            if(b.travel>=limit-0.001f){
                if(b.returning) b.volley=0;
                else{
                    b.returning=true;
                    b.travel=0;
                    b.vx=-b.vx;b.vy=-b.vy;
                    b.delay=0.28f;
                }
            }
        }
    }
}
