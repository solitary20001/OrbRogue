#include "../Form1.h"

namespace CppCLRWinFormsProject {

void Form1::draw_actor(Graphics^ g, float x, float y, float hp, float maxHP, int index)
{
    PointF point = screen_point(x, y);
    bool isPlayer = index < 0;
    Color color = cyan();
    bool dragon = game.is_boss(index);
    if (!isPlayer) color = dragon ? dragon_color() : enemy_color(index);
    Color bodyColor = color;
    if (!isPlayer && game.enemies[index].hitFlash > 0) bodyColor = Color::White;
    int slot = isPlayer ? ActorArt::Player : (dragon ? ActorArt::Boss + game.dragon : ActorArt::enemySlot(game.enemy_kind(index)));
    Image^ sprite = actors[slot];
    if (!isPlayer && sprite == nullptr) sprite = images[1];
    if (dragon)
    {
        SolidBrush^ aura = gcnew SolidBrush(Color::FromArgb(game.breathLeft>0 ? 54 : 23,color));
        g->FillEllipse(aura,RectangleF(point.X-52,point.Y-52,104,104));
        delete aura;
        Pen^ circle = gcnew Pen(Color::FromArgb(175,color),2.0f);
        RectangleF outer(point.X-51,point.Y-51,102,102);
        g->DrawEllipse(circle,outer);
        if (game.breathLeft > 0)
        {
            circle->Width = 5;
            circle->Color = color;
            g->DrawArc(circle,outer,-90.0f,360.0f * game.breathLeft / (game.dragon==2?1.25f:game.breathWindow));
        }
        delete circle;
    }
    if (sprite != nullptr)
    {
        g->DrawImage(sprite,Rectangle((int)point.X-sprite->Width/2,(int)point.Y-sprite->Height/2,sprite->Width,sprite->Height));
    }
    else
    {
        SolidBrush^ brush = gcnew SolidBrush(bodyColor);
        g->FillEllipse(brush, RectangleF(point.X - 18.0f, point.Y - 18.0f, 36.0f, 36.0f));
        delete brush;
        g->FillEllipse(Brushes::Black, RectangleF(point.X - 9.0f, point.Y - 5.0f, 5.0f, 6.0f));
        g->FillEllipse(Brushes::Black, RectangleF(point.X + 4.0f, point.Y - 5.0f, 5.0f, 6.0f));
    }
    if (dragon)
    {
        if (game.dragon==1 && game.breathLeft<=0)
        {
            Pen^ ice = gcnew Pen(frost(),3.0f);
            for(int k=0;k<6;k++) g->DrawLine(ice,polar(point,48,k*1.0472),polar(point,48,(k+1)*1.0472));
            delete ice;
        }
        if (game.dragon==2)
            for(int k=0;k<3;k++)
            {
                PointF moon = polar(point,47,game.elapsed*1.8+k*2.0944);
                g->FillEllipse(Brushes::Indigo,RectangleF(moon.X-5,moon.Y-5,10,10));
                halo(g,moon,6,purple(),2.0f);
            }
        return;
    }
    // 即使共用 enemy.png，仍用異色外框、名字和血條區分敵人種類。
    if (!isPlayer)
    {
        float ringRadius = 21.0f;
        if (game.is_elite(index)) ringRadius = 24.0f;
        Pen^ enemyRing = gcnew Pen(color, game.enemy_enraged(index) ? 2.8f : 1.2f);
        g->DrawEllipse(enemyRing, RectangleF(point.X - ringRadius, point.Y - ringRadius,
            ringRadius * 2.0f, ringRadius * 2.0f));
        delete enemyRing;
    }
    if (isPlayer && game.armor() > 0)
    {
        Pen^ shield = gcnew Pen(frost(), 2.0f);
        g->DrawEllipse(shield, RectangleF(point.X - 25.0f, point.Y - 25.0f, 50.0f, 50.0f));
        delete shield;
    }
    if (isPlayer) return; // 主角雙條在特效後繪製，避免被敵人遮住。
    float fraction = maxHP > 0 ? Math::Max(0.0f, Math::Min(1.0f, hp / maxHP)) : 0;
    bool barAbove = point.Y + 30.0f > 678.0f;
    float barY = point.Y + 25.0f;
    if (barAbove) barY = point.Y - 30.0f;
    g->FillRectangle(Brushes::DimGray, RectangleF(point.X - 23.0f, barY, 46.0f, 5.0f));
    SolidBrush^ bar = gcnew SolidBrush(color);
    g->FillRectangle(bar, RectangleF(point.X - 23.0f, barY, 46.0f * fraction, 5.0f));
    delete bar;
    String^ actorName = enemy_name(index);
    {
        actorName+=String::Format(L" 主動 {0:0} 秒",(int)Math::Ceiling(Math::Max(0.0f,game.enemies[index].nextShot)));

        if (game.enemy_enraged(index)) actorName += L"〔強化〕";
        {
            String^ effect = active_skill(index);
            if (effect->Length) actorName += L" · " + effect;
            if (game.enemies[index].skillFlash > 0) color = Color::FromArgb(255,228,139);
        }
    }
    System::Drawing::SizeF nameSize = g->MeasureString(actorName, smallFont);
    float nameX = Math::Max(26.0f, Math::Min(782.0f - nameSize.Width, point.X - nameSize.Width / 2.0f));
    float nameY = point.Y - 43.0f;
    if (nameY < 226.0f) nameY = point.Y + 33.0f;
    {
        String^ health = String::Format(L"{0:0}/{1:0}", (int)Math::Ceiling(Math::Max(0.0f, hp)), (int)Math::Ceiling(maxHP));
        if(game.is_elite(index) && game.elite_guard_seconds()>0){
            float protectedWidth=46.0f*Math::Min(hp,game.elite_floor())/maxHP;
            g->FillRectangle(Brushes::SteelBlue,RectangleF(point.X-23.0f,barY,protectedWidth,5.0f));
            g->FillRectangle(Brushes::Cyan,RectangleF(point.X-23.0f+protectedWidth,barY,1.5f,5.0f));
        }
        System::Drawing::SizeF healthSize = g->MeasureString(health, smallFont);
        float healthX = Math::Max(26.0f, Math::Min(782.0f - healthSize.Width, point.X - healthSize.Width / 2.0f));
        float healthY = point.Y + 33.0f;
        if (point.Y - 43.0f < 226.0f) healthY = nameY + nameSize.Height + 1.0f;
        if (barAbove || healthY + healthSize.Height > 678.0f)
        {
            healthY = barY - healthSize.Height - 2.0f;
            nameY = healthY - nameSize.Height - 2.0f;
        }
        // 靠邊時翻到場內，再 clamp 文字框，避免被 arena 的 SetClip 裁掉。
        healthY = Math::Max(226.0f, Math::Min(678.0f - healthSize.Height, healthY));
        draw_text(g, health, smallFont, color, healthX, healthY);
        if (game.is_elite(index))
        {
            // 血條上的刻度只顯示強化門檻；實際判斷仍由核心負責。
            float markX = point.X - 23.0f + 46.0f * game.eliteEnrageThreshold;
            Pen^ marker = gcnew Pen(Color::White, 1.0f);
            g->DrawLine(marker, PointF(markX, barY - 2.0f), PointF(markX, barY + 7.0f));
            delete marker;
        }
    }
    nameY = Math::Max(226.0f, Math::Min(678.0f - nameSize.Height, nameY));
    draw_text(g, actorName, smallFont, color, nameX, nameY);

}

}
