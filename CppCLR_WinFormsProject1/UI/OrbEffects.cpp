#include "../Form1.h"

namespace CppCLRWinFormsProject {

void Form1::element_fx(Graphics^ g, PointF player, float scale)
{
    if (game.armor() > 0)
    {
        Pen^ shield = gcnew Pen(frost(),3.0f);
        for (int j=0;j<6;++j)
            g->DrawArc(shield,RectangleF(player.X-27,player.Y-27,54,54),game.elapsed*40.0f+j*60.0f,45.0f);
        delete shield;
    }
    if (game.darkFlash > 0)
    {
        PointF center=screen_point(game.blastX,game.blastY);
        float u=game.darkFlash/1.05f;
        float r=game.darkRadius*scale*(1-u*u*u);
        SolidBrush^ shade=gcnew SolidBrush(Color::FromArgb((int)(145*u),60,10,105));
        g->FillEllipse(shade,RectangleF(center.X-r,center.Y-r,r*2,r*2));
        delete shade;
        halo(g,center,r,Color::FromArgb((int)(180*u),155,45,255),18.0f);
        halo(g,center,r,Color::FromArgb((int)(255*u),255,193,255),4.0f);
        halo(g,center,game.darkRadius*scale*u,Color::FromArgb((int)(190*u),238,91,255),3.0f);
        Pen^ ray=gcnew Pen(Color::FromArgb((int)(255*u),255,156,253),3.0f);
        for(int j=0;j<24;j++){
            double a=j*0.261799+0.35*u;
            float end=r*(0.77f+0.11f*(j%4));
            g->DrawLine(ray,polar(center,end*(1-0.52f*u),a),polar(center,end,a));
        }
        for(int j=0;j<GameSession::EnemyCount;j++){
            if(game.blastLoss[j]<=0) continue;
            PointF t=screen_point(game.hitX[j],game.hitY[j]);
            halo(g,t,18+35*(1-u),Color::FromArgb((int)(255*u),Color::White),4.0f);
            if(u>0.60f) g->DrawLine(ray,center,t);
        }
        delete ray;
    }
    for (int i=0;i<GameSession::EnemyCount;i++)
    {
        if (!game.enemy_spawned(i) || !game.enemies[i].enable) continue;
        PointF t = screen_point(game.enemies[i].pos.X,game.enemies[i].pos.Y);
        if (game.has_dot(i))
        {
            int poison=game.poison_stacks(i);
            if(poison>0){
                float px=Math::Max(26.0f,Math::Min(741.0f,t.X+23.0f));
                float py=Math::Max(226.0f,Math::Min(656.0f,t.Y-24.0f));
                g->FillRectangle(Brushes::DarkGreen,RectangleF(px,py,41,20));
                draw_text(g,String::Format(L"毒×{0}",poison),smallFont,Color::White,px+2,py+1);
            }
            for (int j=0;j<3;++j)
            {
                float u=game.elapsed*1.6f+j/3.0f;
                u-=(float)Math::Floor(u);
                g->FillEllipse(Brushes::LightCyan,RectangleF(t.X-32+j*5,t.Y+16-u*41,4,7));
            }
        }
        if (game.enemies[i].skillFlash>0)
            halo(g,t,29+7*(float)Math::Sin(game.elapsed*12),Color::Gold,2.5f);
        if (game.lightningStacks<=0 || game.enemy_distance(i)>game.effective_lightning_radius()) continue;
        PointF prev=player;
        Pen^ arc=gcnew Pen(Color::Gold,2.0f);
        for (int j=1;j<=8;++j)
        {
            float off = j==8 ? 0.0f : 7.0f*(float)Math::Sin(j*9.1+game.elapsed*29);
            PointF next(player.X+(t.X-player.X)*j/8+off,player.Y+(t.Y-player.Y)*j/8-off);
            arc->Color=Color::FromArgb(62,Color::Gold);
            arc->Width=6.0f;
            g->DrawLine(arc,prev,next);
            arc->Color=Color::Gold;
            arc->Width=1.7f;
            g->DrawLine(arc,prev,next);
            prev=next;
        }
        delete arc;
    }
}

}
