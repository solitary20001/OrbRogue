#include "../Form1.h"

namespace CppCLRWinFormsProject {

// 所有動畫共用戰鬥時鐘，暫停不會改變彈道或傷害。
Color Form1::bolt_color(int style)
{
    switch (style)
    {
    case GameSession::Spark: return Color::Gold;
    case GameSession::Fang: return Color::DeepSkyBlue;
    case GameSession::Boulder: return Color::SandyBrown;
    case GameSession::Seal: return Color::HotPink;
    case GameSession::Flame: return Color::OrangeRed;
    case GameSession::Crystal: return Color::Cyan;
    case GameSession::Shadow: return Color::MediumOrchid;
    default: return Color::Tomato;
    }
}

void Form1::halo(Graphics^ g, PointF p, float r, Color tint, float width)
{
    Pen^ pen = gcnew Pen(tint,width);
    g->DrawEllipse(pen, RectangleF(p.X-r,p.Y-r,2*r,2*r));
    delete pen;
}

PointF Form1::polar(PointF center, float r, double a)
{
    return PointF(center.X + r*(float)Math::Cos(a),center.Y + r*(float)Math::Sin(a));
}

// 小型實心彈頭可躲避。蓄力時只顯示方向線，飛行後加短尾跡。
void Form1::draw_barrage(Graphics^ g, PointF player, float scale)
{
    Color ink=game.dragon==0?Color::OrangeRed:game.dragon==1?Color::Aqua:Color::Violet;
    bool visible=false;
    for(int i=0;i<GameSession::BarrageSlots;i++){
        if(game.barrage[i].volley==0) continue;
        visible=true;
        if(!game.boss_stage()){
            ink=enemy_color(game.barrage[i].owner);
            if(game.barrage[i].kind==0) ink=Color::Turquoise;
            if(game.barrage[i].kind==4) ink=Color::HotPink;
            if(game.barrage[i].kind==3) ink=Color::Violet;
            if(game.barrage[i].kind==8) ink=Color::DeepSkyBlue;
            if(game.barrage[i].kind==9) ink=Color::Orange;
        }
        float wait=game.barrage[i].delay;
        PointF p=screen_point(game.barrage[i].pos.X,game.barrage[i].pos.Y);
        double a=Math::Atan2(game.barrage[i].vy,game.barrage[i].vx);
        if(wait>0){
            if(game.barrage[i].kind==8 && wait<=0.38f){
                halo(g,p,11+wait*12,Color::DeepSkyBlue,2.0f);
                fx_streak(g,p,polar(p,37,a),Color::LightSkyBlue,2.0f);
            }else if(game.barrage[i].kind==9 && !game.barrage[i].splitRock && wait<=0.25f){
                halo(g,p,7+wait*17,Color::Orange,2.0f);
                fx_streak(g,p,polar(p,26,a),Color::Gold,2.0f);
            }else if(game.boss_stage() && game.dragon==2){
                halo(g,p,8+wait*9,Color::Violet,2.0f);
                halo(g,p,5,Color::MediumPurple,3.0f);
                fx_streak(g,p,polar(p,32,a),Color::FromArgb(195,ink),2.0f);
            }else if(game.barrage[i].returning){
                halo(g,p,8+wait*12,Color::White,2.0f);
                fx_streak(g,p,polar(p,27,a),ink,2.0f);
            }else if(wait<=0.26f) fx_streak(g,polar(p,18,a),polar(p,46,a),Color::FromArgb(190,ink),2.0f);
            continue;
        }
        if(game.barrage[i].splitRock){
            halo(g,p,10,Color::SandyBrown,3.0f);
            double spin=game.elapsed*6;
            for(int n=0;n<3;n++){
                double ray=spin+n*2.0944;
                fx_streak(g,polar(p,7,ray),polar(p,12,ray),Color::Gold,2.0f);
            }
        }
        if(game.barrage[i].kind==3) halo(g,p,8,Color::MediumOrchid,1.5f);
        if(game.barrage[i].returning) halo(g,p,9,Color::DeepSkyBlue,2.0f);
        fx_streak(g,polar(p,-17,a),p,Color::FromArgb(158,ink),3.0f);
        float r=7.0f*scale;
        halo(g,p,r+1,Color::FromArgb(225,16,8,32),4.0f);
        halo(g,p,r-1,ink,3.0f);
        g->FillEllipse(Brushes::White,RectangleF(p.X-3,p.Y-3,6,6));
    }
    if(visible){
        halo(g,player,10.0f*scale,Color::Black,3.0f);
        halo(g,player,10.0f*scale,Color::White,1.5f);
    }
}

}
