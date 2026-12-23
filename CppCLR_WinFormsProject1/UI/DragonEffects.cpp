#include "../Form1.h"

namespace CppCLRWinFormsProject {

// 從鎖定座標繪製。龍和玩家移動後，預警與落點仍保持一致。
void Form1::dragon_field(Graphics^ g,float scale,bool follow,float progress,bool warning)
{
    PointF c=follow?screen_point(game.followX,game.followY):screen_point(game.castX,game.castY);
    float t=Math::Max(0.0f,Math::Min(1.0f,progress));
    int alpha=(int)(warning?85+95*t:245*(1-t));
    float r=game.dangerRadius()*scale;
    if(game.dragon==GameSession::Ember)
    {
        double direction=follow?game.followAngle:game.castAngle;
        double half=game.halfAngle()*0.017453293;
        for(int j=0;j<25;++j){
            double a=direction+half*(j-12)/12;
            float cycle=(j*17%25)*0.04f+t*3;
            float v=warning?(0.15f+0.84f*(cycle-(int)cycle)):Math::Min(1.0f,t*2.5f);
            if(follow) v=0.24f+0.72f*((j*13%25)*0.04f);
            float outer=r*v;
            float inner=Math::Max(0.0f,outer-(warning?10:55+10*(j%4)));
            Color fire=Color::FromArgb(alpha,j%3==1?Color::Gold:Color::OrangeRed);
            if(follow){
                PointF ember=polar(c,outer,a);
                float rise=10+6*(float)Math::Sin(18*t+j);
                fx_streak(g,ember,PointF(ember.X+3,ember.Y-rise),fire,3.0f);
            }else{
                fx_streak(g,polar(c,inner,a),polar(c,outer,a),fire,warning?1.6f:5.0f);
            }
        }
        if(!warning && !follow) fx_burst(g,c,Color::Orange,t,47,9);
    }
    else if(game.dragon==GameSession::Glacier)
    {
        float inner=follow?0.0f:game.safeCore()*scale;
        if(follow) r=135*scale;
        float reach=warning?r-(r-inner)*t*0.75f:inner+(r-inner)*Math::Min(1.0f,t*2);
        Color ice=Color::FromArgb(alpha,Color::Cyan);
        halo(g,c,reach,ice,warning?1.5f:5.0f);
        for(int j=0;j<(follow?12:24);j++){
            double a=j*(follow?0.523599:0.261799)+t*(warning?0.8:0.18);
            float size=warning?11:22+5*(j%3);
            float tip=Math::Min(r,reach+size*0.45f);
            float root=Math::Max(inner,tip-size);
            PointF point=polar(c,tip,a);
            fx_streak(g,polar(c,root,a-0.047),point,ice,warning?1.6f:3.0f);
            fx_streak(g,point,polar(c,root,a+0.047),Color::FromArgb(alpha,Color::White),1.6f);
        }
        if(!warning && !follow && !game.avoided)
        {
            for(int j=0;j<6;j++){
                double a=j*1.0472+t*2;
                PointF orb=polar(c,(1-t)*r*0.76f,a);
                halo(g,orb,4,Color::FromArgb(alpha,Color::SpringGreen),3.0f);
            }
        }
    }
    else
    {
        Color shade=Color::FromArgb(alpha,Color::MediumOrchid);
        for(int j=0;j<4;j++){
            double a=j*1.57079633+(follow?0.78539816:0.0);
            if(!warning) fx_streak(g,c,polar(c,1000,a),shade,4+14*(1-t));
            for(int n=0;n<9;n++){
                float distance=22+n*77+(warning?70*(1-t):70*t);
                PointF tip=polar(c,distance,a);
                double back=warning?a:a+3.14159;
                fx_streak(g,tip,polar(tip,16,back-0.6),shade,2.2f);
                fx_streak(g,tip,polar(tip,16,back+0.6),shade,2.2f);
            }
        }
        halo(g,c,warning?10+24*(1-t):8+33*t,Color::FromArgb(alpha,Color::Violet),3.0f);
    }
}

void Form1::dragon_effect(Graphics^ g,float scale)
{
    PointF c=screen_point(game.enemies[0].pos.X,game.enemies[0].pos.Y);
    if(game.dragon==GameSession::Eclipse && game.breathLeft<=0)
        for(int i=0;i<game.marks && i<3;i++){
            PointF mark=polar(c,39,game.elapsed*2+i*2.094395);
            halo(g,mark,6,Color::Violet,3.0f);
            halo(g,mark,2,Color::White,2.0f);
        }
    if(game.breathLeft>0){
        dragon_field(g,scale,false,1-game.breathLeft/game.castLength(),true);
    }else if(game.breathFlash>0.55f){
        float t=(1.2f-game.breathFlash)/0.65f;
        dragon_field(g,scale,false,t,false);
    }
    if(game.followLeft>0)
    {
        float duration=game.dragon==0?2.4f:game.dragon==1?1.65f:1.10f;
        dragon_field(g,scale,true,1-game.followLeft/duration,true);
    }
    if(game.followFlash>0) dragon_field(g,scale,true,1-game.followFlash/0.45f,false);
}
}
