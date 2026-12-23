#include "../Form1.h"

namespace CppCLRWinFormsProject {

// 預警固定在起手時的位置。使用與判定相同的半徑、角度和線寬。
void Form1::draw_follow(Graphics^ g,float scale)
{
    PointF c=screen_point(game.followX,game.followY);
    Color tone=game.dragon==0?Color::OrangeRed:game.dragon==1?Color::DeepSkyBlue:Color::Violet;
    SolidBrush^ field=gcnew SolidBrush(Color::FromArgb(game.follow_danger()?114:68,tone));
    Pen^ edge=gcnew Pen(tone,2.5f);
    if(game.dragon==0){
        float r=game.dangerRadius()*scale;
        float start=game.followAngle*57.29578f-game.halfAngle();
        g->FillPie(field,c.X-r,c.Y-r,2*r,2*r,start,2*game.halfAngle());
        g->DrawPie(edge,c.X-r,c.Y-r,2*r,2*r,start,2*game.halfAngle());
        for(int j=0;j<32;j++){
            PointF p=polar(c,r*(0.16f+0.025f*j),game.followAngle+game.halfAngle()*0.017453293*((j*7)%31-15)/15.0);
            g->DrawLine(edge,p.X,p.Y,p.X+2.0f,p.Y-7.0f-4.0f*(float)Math::Sin(j+game.followLeft*12));
        }
    }else if(game.dragon==1){
        float r=135*scale;
        g->FillEllipse(field,RectangleF(c.X-r,c.Y-r,2*r,2*r));
        halo(g,c,r,tone,2.5f);
        halo(g,c,r*game.followLeft/1.65f,Color::White,2.0f);
    }else{
        float w=45*scale;
        Pen^ band=gcnew Pen(field,2*w);
        for(int j=0;j<2;j++){
            double a=0.785398+j*1.570796;
            g->DrawLine(band,polar(c,-1000,a),polar(c,1000,a));
            for(int n=-1;n<=1;n+=2){
                PointF p=polar(c,n*w,a+1.570796);
                g->DrawLine(edge,polar(p,-1000,a),polar(p,1000,a));
            }
        }
        delete band;
    }
    delete edge;
    delete field;
}

void Form1::draw_danger(Graphics^ g,float scale)
{
    PointF c=screen_point(game.castX,game.castY);
    float r=game.dangerRadius()*scale;
    Color red=Color::FromArgb(255,82,69);
    Color fill=Color::FromArgb(game.danger_here()?88:51,red);
    SolidBrush^ wash=gcnew SolidBrush(fill);
    Pen^ edge=gcnew Pen(red,2.3f);
    if(game.dragon==0){
        float start=game.castAngle*57.29578f-game.halfAngle();
        g->FillPie(wash,c.X-r,c.Y-r,2*r,2*r,start,2*game.halfAngle());
        g->DrawPie(edge,c.X-r,c.Y-r,2*r,2*r,start,2*game.halfAngle());
    }else if(game.dragon==1){
        float inner=game.safeCore()*scale;
        halo(g,c,(r+inner)*0.5f,fill,r-inner);
        halo(g,c,r,red,2.5f);
        halo(g,c,inner,cyan(),3.0f);
    }else{
        g->FillRectangle(wash,RectangleF(24,c.Y-r,760,2*r));
        g->FillRectangle(wash,RectangleF(c.X-r,224,2*r,456));
        for(int k=-1;k<=1;k+=2){
            g->DrawLine(edge,PointF(24,c.Y+k*r),PointF(784,c.Y+k*r));
            g->DrawLine(edge,PointF(c.X+k*r,224),PointF(c.X+k*r,680));
        }
    }
    delete edge;
    delete wash;
}

Color Form1::dragon_color()
{
    if (game.breathFlash > 0 && game.avoided) return cyan();
    if (game.dragon == 1) return frost();
    if (game.dragon == 2) return purple();
    if (game.breathLeft > 0) return Color::FromArgb(255,197,84);
    return game.enemy_enraged(0) ? Color::FromArgb(255,95,96) : Color::FromArgb(255,153,95);
}

void Form1::draw_dragon_panel(Graphics^ g)
{
    float hp = Math::Max(0.0f,game.enemies[0].point.HP);
    float maxHP = game.enemy_max_hp(0);
    Color accent = dragon_color();
    Color track = Color::FromArgb(50,57,75);
    bool charging = game.breathLeft > 0;
    int stage=game.dragon_phase();
    fill_rectangle(g,Color::FromArgb(32,30,46),Rectangle(24,690,1072,76));
    fill_rectangle(g,accent,Rectangle(24,690,4,76));
    String^ mode = dragon_name(game.dragon) + L"  ·  第一階段";
    if(stage==2) mode=dragon_name(game.dragon) + L"  ·  第二階段  狂暴";
    if(stage==3){
        if(game.dragon==0) mode=L"燼冠紅龍  ·  第三階段  焚天";
        if(game.dragon==1) mode=L"霜鏡白龍  ·  第三階段  雙霜";
        if(game.dragon==2) mode=L"蝕月影龍  ·  第三階段  錯影";
    }
    if (!game.enemies[0].enable) mode = dragon_name(game.dragon) + L"  ·  結算中";
    draw_text(g,mode,headingFont,accent,44,701);
    draw_text(g,String::Format(L"{0:0}  /  {1:0}  HP", Math::Ceiling((double)hp),maxHP),
        bodyFont,Color::White,386,704);
    fill_rectangle(g,track,Rectangle(46,735,480,12));
    fill_rectangle(g,accent,Rectangle(46,735,(int)(480*hp/maxHP),12));
    if(game.guard_seconds()>0 && game.enemies[0].enable){
        int width=(int)(480*game.boss_floor()/maxHP);
        fill_rectangle(g,Color::FromArgb(68,101,137),Rectangle(46,735,width,12));
        fill_rectangle(g,cyan(),Rectangle(46+width,733,2,16));
        draw_text(g,String::Format(L"限傷 {0} 秒",game.guard_seconds()),bodyFont,cyan(),275,704);
    }
    fill_rectangle(g,Color::White,Rectangle(46+(int)(480*game.eliteEnrageThreshold),732,2,18));

    fill_rectangle(g,Color::White,Rectangle(166,732,2,18));
    String^ prompt;
    if (game.paused) prompt = L"戰鬥暫停    按 SPACE 繼續";
    else if (!game.enemies[0].enable) prompt = L"等待在途攻擊結算";
    else if(game.followLeft>0) prompt=game.follow_danger()?L"追擊中  ·  離開預警範圍":L"已離開危險區  ·  保持走位";
    else prompt=boss_prompt();
    draw_text(g,prompt,bodyFont,accent,559,704);
    fill_rectangle(g,track,Rectangle(562,735,510,12));
    if(game.followLeft>0){
        float length=game.dragon==0?2.4f:game.dragon==1?1.65f:1.10f;
        fill_rectangle(g,accent,Rectangle(562,735,(int)(510*game.followLeft/length),12));
    }
    else if(charging){
        float progress=1.0f-game.breathLeft/game.castLength();
        fill_rectangle(g,game.danger_here()?Color::Salmon:cyan(),Rectangle(562,735,(int)(510*progress),12));
    }
    else if(game.dragon==2 && !charging)
    {
        float ratio=game.marks/3.0f;
        fill_rectangle(g,purple(),Rectangle(562,735,(int)(510*ratio),12));
    }
    else if(game.dragon==1 && !charging)
    {
        float ratio=1.0f-game.enemies[0].nextShot/game.cadence(0);
        if(ratio>0) fill_rectangle(g,cyan(),Rectangle(562,735,(int)(510*ratio),12));
    }

    else if (game.breathFlash > 0)
        fill_rectangle(g,accent,Rectangle(562,735,510,12));
    else if (game.enemies[0].enable)
    {
        float ratio = 1.0f - game.breathWait / game.breathDelay;
        fill_rectangle(g,Color::FromArgb(179,112,86),Rectangle(562,735,(int)(510*ratio),12));
    }
}

}
