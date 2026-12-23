#include "../Form1.h"

namespace CppCLRWinFormsProject {

// 每個敵人有獨立的倒數。只畫退場，不再次判定命中或發獎。
void Form1::draw_defeated(Graphics^ g)
{
    for(int i=0;i<GameSession::EnemyCount;++i){
        float left=game.deathLeft[i];
        if(left<=0) continue;
        float fade=left/game.death_duration(i);
        float t=1.0f-fade;
        bool boss=game.is_boss(i);
        bool elite=game.is_elite(i);
        Color tint=boss?dragon_color():enemy_color(i);
        PointF center=screen_point(game.enemies[i].pos.X,game.enemies[i].pos.Y);
        float size=boss?54.0f:elite?40.0f:28.0f;
        int count=boss?24:elite?16:10;
        float spread=1.0f-fade*fade;
        int slot=boss?ActorArt::Boss+game.dragon:ActorArt::enemySlot(game.enemy_kind(i));
        Image^ sprite=actors[slot];
        if(sprite==nullptr) sprite=images[1];
        if(t<0.38f && sprite!=nullptr){
            float r=size*(1.0f-t*t*6.5f);
            g->DrawImage(sprite,RectangleF(center.X-r,center.Y-r,2*r,2*r));
        }
        if(t<0.33f){
            float flash=1.0f-3*t;
            float r=size*flash;
            SolidBrush^ coreLight=gcnew SolidBrush(Color::FromArgb((int)(220*flash),Color::White));
            g->FillEllipse(coreLight,RectangleF(center.X-r,center.Y-r,2*r,2*r));
            delete coreLight;
        }
        halo(g,center,size*(0.65f+1.75f*spread),Color::FromArgb((int)(230*fade),tint),1+4*fade);
        if(boss || elite)
            halo(g,center,size*(0.3f+1.5f*spread),Color::FromArgb((int)(185*fade),Color::Gold),1+2*fade);
        for(int k=0;k<count;++k){
            double a=6.2831853*k/count+i*0.8+t*0.18;
            float distance=size*(0.4f+spread*(1.15f+0.23f*((k*7+i)%6)));
            PointF tip=polar(center,distance,a);
            PointF tail=polar(center,distance-size*(0.12f+0.42f*fade),a);
            float drop=size*t*t*0.85f;
            tip.Y+=drop;
            tail.Y+=drop;
            Color spark=(k%3==0)?Color::White:tint;
            fx_streak(g,tail,tip,Color::FromArgb((int)(250*fade),spark),1+3*fade);
        }
    }
}

// 只讀戰鬥狀態。以戰鬥時間取代額外的計時器和亂數。
void Form1::fx_streak(Graphics^ g, PointF a, PointF b, Color ink, float width)
{
    Pen^ glow=gcnew Pen(Color::FromArgb(ink.A/4,ink),width*3.2f);
    glow->StartCap=LineCap::Round;
    glow->EndCap=LineCap::Round;
    g->DrawLine(glow,a,b);
    glow->Color=ink;
    glow->Width=width;
    g->DrawLine(glow,a,b);
    delete glow;
}

void Form1::fx_burst(Graphics^ g, PointF c, Color ink, float progress, float radius, int count)
{
    float t=Math::Max(0.0f,Math::Min(1.0f,progress));
    if(t>=1) return;
    float wave=1-(1-t)*(1-t);
    Color tint=Color::FromArgb((int)(245*(1-t)),ink);
    halo(g,c,4+radius*wave*0.74f,tint,1+4*(1-t));
    for(int j=0;j<count;j++)
    {
        double angle=j*6.283185/count+0.19*t;
        float length=radius*(0.72f+0.14f*(j%3));
        fx_streak(g,polar(c,length*wave*0.71f,angle),polar(c,length*wave+6,angle),tint,2.4f);
    }
}

void Form1::enemy_effect(Graphics^ g, int i)
{
    int k=game.enemy_kind(i);
    PointF c=screen_point(game.enemies[i].pos.X,game.enemies[i].pos.Y);
    float flash=game.enemies[i].skillFlash;
    int shots=game.enemies[i].shotsFired;
    float clock=game.elapsed;
    float unit=760.0f/GameSession::ArenaWidth;
    if(game.guarded(i)){
        int mate=game.partner(i);
        PointF protector=screen_point(game.enemies[mate].pos.X,game.enemies[mate].pos.Y);
        fx_streak(g,c,protector,Color::FromArgb(165,Color::SkyBlue),2.0f);
        halo(g,c,25,Color::SkyBlue,2.0f);
    }
    if(k==1 && shots%2==1)
        halo(g,c,unit*GameSession::ClawRange,Color::OrangeRed,2.0f);
    if(k==6 && shots%3==2)
        halo(g,c,unit*GameSession::GroundRange,Color::Turquoise,2.0f);
    if(game.enemies[i].traitFlash>0){
        Color tint=k==1?Color::OrangeRed:k==6?Color::Cyan:k==4 && game.partner(i)<0?Color::HotPink:Color::SpringGreen;
        halo(g,c,26+14*(1-game.enemies[i].traitFlash),tint,2.0f);
    }
    if(game.enemies[i].emberWait>0){
        PointF target=screen_point(game.enemies[i].emberCenter.X,game.enemies[i].emberCenter.Y);
        float r=unit*GameSession::EmberRadius;
        float u=1-game.enemies[i].emberWait/1.1f;
        SolidBrush^ danger=gcnew SolidBrush(Color::FromArgb(45+(int)(90*u),Color::OrangeRed));
        g->FillEllipse(danger,RectangleF(target.X-r,target.Y-r,r*2,r*2));
        delete danger;
        halo(g,target,r,Color::OrangeRed,3.0f);
        halo(g,target,r*u,Color::Gold,2.0f);
    }
    if(k==6 && shots%3==2)
        for(int j=0;j<3;j++) {
            double a=clock*5+j*2.0944;
            fx_streak(g,polar(c,26,a),polar(c,31,a+0.17),electric(),2.0f);
        }
    if(k==2 || k==3)
    {
        int plates=k==2?3-game.enemies[i].shellBlocks:game.enemies[i].shellBlocks;
        for(int j=0;j<plates;j++){
            double a=clock*1.8+j*2.0944;
            fx_streak(g,polar(c,27,a-0.32),polar(c,28,a+0.32),k==2?frost():Color::HotPink,4.0f);
        }
    }
    if(flash<=0) return;
    float duration=(k==5 || k==7)?1.1f:k==2?0.65f:k==3 && game.enemies[i].shellBlocks==0?0.6f:game.is_elite(i)?1.0f:0.85f;
    float t=1-Math::Min(1.0f,flash/duration);
    int alpha=(int)(244*(1-t*t));
    if(k==0){
        PointF old=screen_point(game.enemies[i].blinkFrom.X,game.enemies[i].blinkFrom.Y);
        for(int j=0;j<5;j++){
            float u=j*0.2f;
            PointF ghost=PointF(old.X+(c.X-old.X)*u,old.Y+(c.Y-old.Y)*u);
            halo(g,ghost,17*(1-t)+3,Color::FromArgb(alpha*(5-j)/6,Color::Turquoise),2.0f);
        }
        fx_burst(g,c,Color::Turquoise,t,47,9);
    }else if(k==1 || k==8){
        Color claw=Color::FromArgb(alpha,k==1?Color::DeepSkyBlue:Color::LightCyan);
        for(int j=-1;j<=1;j++){
            PointF p=PointF(c.X+9*j+10*t,c.Y-10*t);
            fx_streak(g,PointF(p.X-22,p.Y+20),PointF(p.X+20,p.Y-16),claw,2.4f);
        }
    }else if(k==2 || k==3){
        Color shield=Color::FromArgb(alpha,k==2?Color::LightSteelBlue:Color::HotPink);
        for(int j=0;j<6;j++){
            double a=1.047198*j;
            float r=26+11*t;
            fx_streak(g,polar(c,r,a),polar(c,r,a+1.047198),shield,2.8f);
        }
    }else if(k==4 || k==5){
        Color heal=Color::FromArgb(alpha,k==4?Color::HotPink:Color::SpringGreen);
        for(int j=-1;j<=1;j++){
            float x=c.X+23*j,y=c.Y+17-54*t-12*(j==0?1:0);
            fx_streak(g,PointF(x-5,y),PointF(x+5,y),heal,3.0f);
            fx_streak(g,PointF(x,y-5),PointF(x,y+5),heal,3.0f);
        }
        if(k==5) for(int j=0;j<8;j++){
            double a=j*0.7854;
            PointF leaf=polar(c,25+23*t,a);
            fx_streak(g,polar(c,21,a-0.12),leaf,heal,3.0f);
        }
    }else if(k==6){
        Color zap=Color::FromArgb(alpha,electric());
        for(int j=0;j<5;j++){
            double a=1.2566*j+0.6*t;
            PointF p=polar(c,37,a+0.25);
            PointF q=polar(c,33,a-0.09);
            fx_streak(g,polar(c,20,a),p,zap,2.0f);
            fx_streak(g,p,q,zap,2.0f);
            fx_streak(g,q,polar(c,49+12*t,a),zap,2.0f);
        }
    }else if(k==7 || k==9){
        fx_burst(g,c,k==7?Color::OrangeRed:Color::SandyBrown,t,60,11);
        for(int j=0;j<9;j++){
            PointF p=polar(c,22+32*t,j*0.6981);
            fill_rectangle(g,Color::FromArgb(alpha,Color::Orange),Rectangle((int)p.X,(int)(p.Y+25*t*t),6,5));
        }
    }
}

void Form1::elite_effect(Graphics^ g, float scale)
{
    if(game.zoneKind==0 || (game.zoneLeft<=0 && game.zoneFlash<=0)) return;
    bool warning=game.zoneLeft>0;
    float u=warning?1-game.zoneLeft/game.zoneDuration:1-game.zoneFlash/0.60f;
    PointF c=screen_point(game.zoneX,game.zoneY);
    float r=game.zoneRadius*scale;
    if(game.zoneKind==3){
        if(!warning) fx_burst(g,c,Color::HotPink,u,r,18);
        for(int j=0;j<12;j++){
            double a=j*0.523599+u*1.57;
            float radius=warning?r-6:r*(0.15f+0.85f*u);
            Color ink=Color::FromArgb((int)(warning?160:240*(1-u)),Color::HotPink);
            fx_streak(g,polar(c,radius-6,a-0.06),polar(c,radius,a),ink,2.0f);
            fx_streak(g,polar(c,radius,a),polar(c,radius-6,a+0.06),ink,2.0f);
        }
    }else if(game.zoneKind==8){
        PointF end=screen_point(game.endX,game.endY);
        double a=Math::Atan2(end.Y-c.Y,end.X-c.X);
        float step=warning?u:Math::Min(1.0f,u*3);
        PointF at=PointF(c.X+(end.X-c.X)*step,c.Y+(end.Y-c.Y)*step);
        for(int j=-1;j<=1;j++){
            float side=j*r*0.56f;
            PointF p=polar(warning?at:c,side,a+1.5708);
            PointF q=polar(at,side,a+1.5708);
            fx_streak(g,warning?polar(p,-12,a):p,q,Color::FromArgb((int)(warning?190:240*(1-u)),warning?Color::Orange:Color::SkyBlue),3.0f);
        }
        if(!warning && step>=1) fx_burst(g,end,Color::SkyBlue,(u-0.3333f)*1.5f,r,8);
    }else if(game.zoneKind==9){
        if(warning){
            float y=c.Y-135*(1-u*u);
            PointF rock=PointF(c.X,y);
            fx_streak(g,PointF(c.X,y-43),rock,Color::FromArgb(140,Color::OrangeRed),10.0f);
            halo(g,rock,10+8*u,Color::Orange,4.0f);
            fill_rectangle(g,Color::SandyBrown,Rectangle((int)c.X-8,(int)y-8,16,16));
        }else{
            fx_burst(g,c,Color::Orange,u,r,14);
            for(int j=0;j<9;j++){
                PointF p=polar(c,r*(0.2f+0.8f*u),j*0.698);
                fill_rectangle(g,Color::FromArgb((int)(250*(1-u)),Color::SandyBrown),Rectangle((int)p.X,(int)(p.Y-46*u*(1-u)),8,7));
            }
        }
    }
}

}
