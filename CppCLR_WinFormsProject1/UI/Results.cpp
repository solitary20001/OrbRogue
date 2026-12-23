#include "../Form1.h"

namespace CppCLRWinFormsProject {

Button^ Form1::challenge_button(int x)
{
    Button^ b=gcnew Button();
    b->SetBounds(x,332,294,44);
    b->Font=bodyFont;
    b->FlatStyle=System::Windows::Forms::FlatStyle::Flat;
    b->BackColor=Color::FromArgb(27,77,90);
    b->ForeColor=Color::White;
    b->Visible=false;
    b->Click+=gcnew EventHandler(this,&Form1::challenge_click);
    choicePanel->Controls->Add(b);
    return b;
}

void Form1::challenge_click(Object^ sender,EventArgs^ e)
{
    if(!runtimeReady || !game.challenge_dragon(sender==firstDragon?0:1)) return;
    hurtTicks=0;
    burstKeyHeld=false;
    heldChoices=0;
    refresh_game_ui();
    this->Invalidate();
}

void Form1::result_paint(Object^,PaintEventArgs^ e)
{
    if(!runtimeReady || (game.phase!=2 && game.phase!=3)) return;
    Graphics^ g=e->Graphics;
    g->ScaleTransform(viewScale,viewScale);
    double total=game.total_damage();
    int best=0;
    for(int i=0;i<GameSession::Sources;i++)
    {
        if(game.dealt[i]>game.dealt[best]) best=i;
        int y=133+i*31;
        Color tone=i==0?cyan():i==1?electric():i==2?frost():i==3?purple():i==4?Color::LightSalmon:Color::LightGreen;
        String^ label=i==0?L"普通攻擊":i==1?L"電圈與電擊":i==2?L"冰霜持續":i==3?L"暗爆":i==4?L"融合與追加":L"灼燒與毒傷";
        double f=total>0?game.dealt[i]/total:0.0;
        draw_text(g,label,bodyFont,tone,32,(float)y);
        fill_rectangle(g,Color::FromArgb(39,59,80),Rectangle(158,y+5,292,11));
        if(f>0) fill_rectangle(g,tone,Rectangle(158,y+5,(int)(292*f),11));
        draw_text(g,String::Format(L"{0:0}    /    {1:0}%",game.dealt[i],100*f),bodyFont,Color::White,466,(float)y);
    }
    String^ build=best==0?L"普攻":best==1?L"雷電":best==2?L"冰霜持續":best==3?L"暗爆":best==4?L"融合追擊":L"灼燒與毒傷";
    draw_text(g,String::Format(L"總傷害    {0:0}",total),headingFont,cyan(),668,135);
    draw_text(g,String::Format(L"護甲吸收    {0:0}",game.absorbed),bodyFont,Color::White,668,174);
    draw_text(g,String::Format(L"最高單段    {0:0}",game.biggest),bodyFont,Color::White,668,208);
    draw_text(g,String::Format(L"閃避大招    {0} 次",game.dodges),bodyFont,Color::White,668,242);
    draw_text(g,L"主要輸出    "+(total>0?build:String::Empty),bodyFont,electric(),668,276);
}

// 結局只推進畫面，戰鬥、掉落與傷害已由核心結算。
bool Form1::finishing()
{
    return finishPhase!=0 && finishPhase==game.phase && finishTick<36;
}

void Form1::reveal_result()
{
    if(!finishing() || finishTick<28){
        if(choicePanel->Region!=nullptr) choicePanel->Region=nullptr;
        return;
    }
    float u=(finishTick-27)/9.0f;
    int h=(int)(choicePanel->Height*u*u*(3-2*u));
    choicePanel->Region=gcnew System::Drawing::Region(Rectangle(0,(choicePanel->Height-h)/2,choicePanel->Width,h));
}

void Form1::skip_finish()
{
    finishTick=36;
    refresh_game_ui();
    this->Invalidate();
}

float Form1::finish_ramp(int first,int last)
{
    float t=Math::Min(1.0f,Math::Max(0.0f,(finishTick-first)/(float)(last-first)));
    return t*t*(3-2*t);
}

void Form1::draw_finish(Graphics^ g,Rectangle arena,PointF player)
{
    bool win=finishPhase==2;
    PointF center=win?screen_point(game.enemies[0].pos.X,game.enemies[0].pos.Y):player;
    Color accent=win?Color::FromArgb(255,212,106):Color::FromArgb(255,118,111);
    Color shade=win?Color::FromArgb(9,18,38):Color::FromArgb(29,10,25);
    float dim=finish_ramp(3,20);
    fill_rectangle(g,Color::FromArgb((int)(228*dim),shade),arena);
    float t=finish_ramp(1,24);
    if(t<1){
        float radius=win?18+145*t:102-94*t;
        halo(g,center,radius,Color::FromArgb((int)(210*(1-t)),accent),3.0f);
        Pen^ ray=gcnew Pen(accent,2.0f);
        ray->StartCap=LineCap::Round;
        ray->EndCap=LineCap::Round;
        for(int n=0;n<32;n++){
            double a=n*2.39996;
            float dist=(52+19*(n%7))*(win?t:1-t)+8;
            PointF q=polar(center,dist,a);
            q.Y+=(win?-46:52)*t*t;
            ray->Color=Color::FromArgb((int)(235*(1-t*t)),n%4==0?Color::White:accent);
            g->DrawLine(ray,q,polar(q,3+9*(1-t),a));
        }
        delete ray;
    }
    float show=finish_ramp(7,15)*(1-finish_ramp(24,29));
    if(show>0){
        float y=435+12*(1-show);
        float length=134*show;
        int alpha=(int)(255*show);
        String^ title=win?L"三 關 通 關":L"冒 險 結 束";
        fill_rectangle(g,Color::FromArgb((int)(165*show),8,13,25),Rectangle(24,397,760,110));
        draw_text(g,title,titleFont,Color::FromArgb(alpha,accent),404.0f-g->MeasureString(title,titleFont).Width/2.0f,y);
        Pen^ line=gcnew Pen(Color::FromArgb(alpha,accent),1.5f);
        g->DrawLine(line,404.0f-length,411.0f,404.0f+length,411.0f);
        g->DrawLine(line,404.0f-length,493.0f,404.0f+length,493.0f);
        delete line;
    }
}

}
