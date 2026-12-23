#include "../Form1.h"

namespace CppCLRWinFormsProject {

void Form1::draw_orders(Graphics^ g,PointF player,float scale)
{
    if(game.zoneKind!=0 && (game.zoneLeft>0 || game.zoneFlash>0)){
        PointF a=screen_point(game.zoneX,game.zoneY);
        PointF b=screen_point(game.endX,game.endY);
        float r=game.zoneRadius*scale;
        bool warning=game.zoneLeft>0;
        float u=warning?1.0f-game.zoneLeft/game.zoneDuration:1.0f;
        Color tint=warning?Color::FromArgb(255,89,67):game.zoneHit?Color::OrangeRed:cyan();
        Color wash=Color::FromArgb(warning?42+(int)(55*u):(int)(175*game.zoneFlash),tint);
        Pen^ edge=gcnew Pen(tint,2.5f);
        if(game.zoneKind==8){
            Pen^ path=gcnew Pen(wash,2*r);
            path->StartCap=LineCap::Round;
            path->EndCap=LineCap::Round;
            g->DrawLine(path,a,b);
            delete path;
            double angle=Math::Atan2(b.Y-a.Y,b.X-a.X);
            for(int k=-1;k<=1;k+=2)g->DrawLine(edge,polar(a,r,angle+k*1.5708),polar(b,r,angle+k*1.5708));
            float len=(float)Math::Sqrt((b.X-a.X)*(b.X-a.X)+(b.Y-a.Y)*(b.Y-a.Y));
            for(int k=1;k<=4;k++){
                PointF tip=polar(a,len*k/5,angle);
                g->DrawLine(edge,tip,polar(tip,14,angle+2.5));
                g->DrawLine(edge,tip,polar(tip,14,angle-2.5));
            }
            if(warning)g->DrawLine(edge,a,polar(a,len*u,angle));
        }else{
            SolidBrush^ light=gcnew SolidBrush(wash);
            g->FillEllipse(light,RectangleF(a.X-r,a.Y-r,2*r,2*r));
            delete light;
            halo(g,a,r,tint,2.5f);
            if(warning)halo(g,a,1+(r-1)*u,Color::LightSalmon,3.0f);
            if(game.zoneKind==9){
                g->DrawLine(edge,polar(a,14,0),polar(a,14,3.14159));
                g->DrawLine(edge,polar(a,14,1.5708),polar(a,14,-1.5708));
            }
        }
        delete edge;
    }
    if(game.moving || game.clickFlash>0){
        PointF dest=screen_point(game.goalX,game.goalY);
        Pen^ route=gcnew Pen(Color::FromArgb(169,255,173),2.0f);
        route->DashStyle=DashStyle::Dot;
        g->DrawLine(route,player,dest);
        route->DashStyle=DashStyle::Solid;
        halo(g,dest,6+game.clickFlash*29,route->Color,2.0f);
        for(int j=0;j<4;j++)g->DrawLine(route,polar(dest,9,j*1.5708),polar(dest,15,j*1.5708));
        delete route;
    }
}

System::Void Form1::Form1_Paint(System::Object^ sender, PaintEventArgs^ e)
{
    if (!runtimeReady) return;
    Graphics^ g = e->Graphics;
    if(viewScale<=0) return;
    g->TranslateTransform((float)viewX,(float)viewY);
    g->ScaleTransform(viewScale,viewScale);
    g->SmoothingMode = SmoothingMode::AntiAlias;
    bool battleView=game.phase==0 || game.phase==GameSession::DeathPhase;
    draw_wallet(g);
    fill_rectangle(g, Color::FromArgb(19, 32, 50), Rectangle(24, 92, 1072, 105));
    if(battleView){
        for(int k=1;k<=3;k++)
            draw_text(g,String::Format(orb_name(k)+L" Lv.{0}",game.stacks(k)),bodyFont,orb_color(k),42,97+30*(k-1));
        for(int k=1;k<=3;k++)
            if(game.evolution[k]>0) draw_text(g,evolution_name(k,game.evolution[k]),smallFont,muted(),113,99+30*(k-1));
        if(game.evolution[1]==1)
            draw_text(g,String::Format(L"{0}/3",game.thunderHits),smallFont,electric(),169,99);
    }
    else draw_text(g, L"球位佇列", headingFont, Color::White, 42, 112);
    if(!battleView) draw_text(g, L"由左到右 / 先進先出", smallFont, muted(), 42, 151);
    for (int i = 0; i < game.orb_capacity(); ++i)
    {
        int gap=game.orb_capacity()==4?132:176;
        int x = 207 + i * gap;
        fill_rectangle(g, Color::FromArgb(13, 23, 39), Rectangle(x, 111, gap-10, 67));
        int kind = i < game.orb_count() ? game.orb_at(i) : 0;
        draw_orb(g, kind, (float)x + 29, 144, 18);
        String^ name = L"空位";
        if (kind == 1) name = L"電球";
        if (kind == 2) name = L"冰球";
        if (kind == 3) name = L"黑球";
        draw_text(g, name, bodyFont, orb_color(kind), (float)x + 58, 121);
        String^ slotText;
        if(kind) slotText=kind==1?L"2 秒電擊":kind==2?L"3 秒回甲":String::Format(L"暗能 +{0:0}",game.reserve);
        else slotText=String::Format(L"空位 {0}",i+1);
        draw_text(g, slotText, smallFont, muted(), (float)x + 54, 151);
    }
    if(!battleView){
    for(int k=1;k<=3;k++)
        draw_text(g,String::Format(orb_name(k)+L" Lv.{0}",game.stacks(k)),headingFont,orb_color(k),749+110*(k-1),106);
    for(int i=0;i<3;i++)
        draw_fusion(g,i,749.0f+110*i,134.0f,true);
    }
    String^ recentCards=String::Empty;
    for(int id=1;id<=GameSession::CardCount;id++)
        if(game.activations[id] && game.elapsed-game.lastProc[id]<1.25f && recentCards->Length<15)
            recentCards+=card_name(id)->Replace(L"〔唯一〕",String::Empty)+L"  ";
    if(battleView && recentCards->Length>0) draw_text(g,L"觸發   "+recentCards,smallFont,electric(),750,161);
    else if(!battleView) draw_text(g,String::Format(L"護甲 {0:0}   /   待爆 {1}   /   迴響 {2}",(int)Math::Ceiling(game.armor()),game.pendingDark,game.echoChoicesRemaining),smallFont,muted(),750,161);
    else draw_text(g,dark_status(),smallFont,game.pendingDark>0?purple():muted(),750,161);
    if (game.phase==GameSession::EventPhase) return;

    Rectangle arena(24, 224, 760, 456);
    fill_rectangle(g, game.boss_stage() ? Color::FromArgb(32,20,34) : Color::FromArgb(10, 24, 36), arena);
    System::Drawing::Drawing2D::GraphicsState^ saved = g->Save();
    g->SetClip(arena);
    Pen^ grid = gcnew Pen(game.boss_stage() ? Color::FromArgb(56,36,47) : Color::FromArgb(29, 45, 61), 1.0f);
    for (int x = 24; x <= 784; x += 61) g->DrawLine(grid, Point(x, 224), Point(x, 680));
    for (int y = 224; y <= 680; y += 61) g->DrawLine(grid, Point(24, y), Point(784, y));
    delete grid;
    PointF player = screen_point(game.player.pos.X, game.player.pos.Y);
    float scale = 760.0f / GameSession::ArenaWidth;
    Pen^ range = gcnew Pen(Color::FromArgb(45, cyan()), 1.0f);
    range->DashStyle = DashStyle::Dash;
    float radius = game.attackRange * scale;
    g->DrawEllipse(range, RectangleF(player.X - radius, player.Y - radius, radius * 2.0f, radius * 2.0f));
    delete range;
    if (game.lightningStacks > 0)
    {
        radius = game.effective_lightning_radius() * scale;
        SolidBrush^ glow = gcnew SolidBrush(Color::FromArgb(20, electric()));
        g->FillEllipse(glow, RectangleF(player.X - radius, player.Y - radius, radius * 2.0f, radius * 2.0f));
        delete glow;
        Pen^ pen = gcnew Pen(electric(), 2.0f);
        g->DrawEllipse(pen, RectangleF(player.X - radius, player.Y - radius, radius * 2.0f, radius * 2.0f));
        delete pen;
    }
    if (game.pendingDark > 0 && game.darkFlash <= 0)
    {
        radius = game.darkRadius * scale;
        Pen^ pen = gcnew Pen(Color::FromArgb(120,purple()),1.5f);
        pen->DashStyle=DashStyle::Dot;
        g->DrawEllipse(pen, RectangleF(player.X - radius, player.Y - radius, radius * 2.0f, radius * 2.0f));
        delete pen;
        if (game.pendingDark > 0) draw_orb(g, 3, player.X + 32, player.Y - 30, 8);
    }
    if (game.frostFlash > 0)
    {
        Pen^ pen = gcnew Pen(frost(), 3.0f);
        g->DrawEllipse(pen, RectangleF(player.X - 36.0f, player.Y - 36.0f, 72.0f, 72.0f));
        delete pen;
    }
    if(game.boss_stage() && game.followLeft>0) draw_follow(g,scale);
    if(game.boss_stage() && game.breathLeft>0) draw_danger(g,scale);
    draw_orders(g,player,scale);
    if(game.phase==0){
        if(game.boss_stage()) dragon_effect(g,scale);
        else {
            elite_effect(g,scale);
            for(int k=0;k<GameSession::EnemyCount;k++)
                if(game.enemy_spawned(k) && game.enemies[k].enable) enemy_effect(g,k);
        }
    }
    element_fx(g,player,scale);
    if(game.thunderFlash>0){
        PointF hit=screen_point(game.thunderX,game.thunderY);
        Color glow=game.thunderCritical?Color::OrangeRed:electric();
        float fade=game.thunderFlash/0.36f;
        PointF prev=PointF(hit.X-18,224);
        for(int j=1;j<=9;j++){
            float offset=j==9?0.0f:(j%2==0?9.0f:-12.0f);
            PointF next=PointF(hit.X+offset,224+(hit.Y-224)*j/9.0f);
            fx_streak(g,prev,next,Color::FromArgb((int)(185*fade),glow),8*fade);
            fx_streak(g,prev,next,Color::FromArgb((int)(250*fade),Color::White),2.5f*fade);
            prev=next;
        }
        halo(g,hit,27+26*(1-fade),Color::FromArgb((int)(230*fade),glow),3.0f);
        if(game.thunderCritical) halo(g,hit,34+30*(1-fade),Color::Gold,1.5f);
    }
    if(game.sparkFlash>0 && game.sparkTarget>=0)
    {
        int i=game.sparkTarget;
        PointF dest=screen_point(game.enemies[i].pos.X,game.enemies[i].pos.Y);
        halo(g,dest,22+game.sparkFlash*65,electric(),3.0f);
        Pen^ spark=gcnew Pen(Color::Gold,2.5f);
        g->DrawLine(spark,player,dest);
        delete spark;
    }
    for (int i = 0; i < GameSession::EnemyCount; ++i)
        if (game.enemy_spawned(i) && game.enemies[i].enable)
            draw_actor(g, game.enemies[i].pos.X, game.enemies[i].pos.Y, game.enemies[i].point.HP, game.enemy_max_hp(i), i);
    int lock = game.approachTarget;
    if (game.phase == 0 && game.enemy_spawned(lock) && game.enemies[lock].enable)
    {
        PointF p = screen_point(game.enemies[lock].pos.X, game.enemies[lock].pos.Y);
        float size = game.is_boss(lock) ? 57.0f : game.is_elite(lock) ? 29.0f : 27.0f;
        Pen^ marker = gcnew Pen(game.enemy_distance(lock) <= game.common_range() ? cyan() : electric(), 2.6f);
        RectangleF box(p.X-size, p.Y-size, size*2, size*2);
        for (int j = 0; j < 4; ++j) g->DrawArc(marker, box, 29.0f + 90.0f*j, 32.0f);
        delete marker;
    }
    draw_actor(g, game.player.pos.X, game.player.pos.Y, game.health(), game.current_max_hp(), -1);
    if (game.attackFlash > 0 && game.lastTarget >= 0 && game.lastTarget < GameSession::EnemyCount)
    {
        PointF target = screen_point(game.enemies[game.lastTarget].pos.X, game.enemies[game.lastTarget].pos.Y);
        Pen^ pen = gcnew Pen(Color::FromArgb(145,cyan()), 4.0f);
        g->DrawLine(pen, player, target);
        pen->Color = Color::White;
        pen->Width = 1.5f;
        g->DrawLine(pen,player,target);
        halo(g,target,10+game.attackFlash*62,cyan(),3.0f);
        delete pen;
    }
    draw_barrage(g,player,scale);
    if(game.contactFlash>0){
        float u=game.contactFlash/0.55f;
        Color orange=Color::FromArgb(255,156,66);
        for(int n=0;n<8;n++){
            double a=n*0.785398;
            Pen^ ray=gcnew Pen(Color::FromArgb((int)(250*u),orange),3.0f);
            g->DrawLine(ray,polar(player,24+12*(1-u),a),polar(player,39+12*(1-u),a));
            delete ray;
        }
        String^ msg=String::Format(L"碰撞  −{0:0}",game.contactLoss);
        if(game.contactBlock>0) msg=String::Format(L"碰撞  護甲 −{0:0}",game.contactBlock)
            +(game.contactLoss>0 ? String::Format(L"  生命 −{0:0}",game.contactLoss) : String::Empty);
        float mx=Math::Max(28.0f,Math::Min(778.0f-g->MeasureString(msg,bodyFont).Width,player.X-42.0f));
        float my=Math::Min(656.0f,player.Y+38.0f);
        draw_text(g,msg,bodyFont,Color::Black,mx+1,my+1);
        draw_text(g,msg,bodyFont,orange,mx,my);
    }
    // 核心真正結算傷害時，才顯示角色身上的衝擊圈。
    if (game.impactFlash > 0)
    {
        float u = game.impactFlash / 0.48f;
        Color c = game.impactDamage > 0 ? Color::Salmon : frost();
        halo(g,player,28+17*(1-u),Color::FromArgb((int)(230*u),bolt_color(game.impactStyle)),3.0f);
        String^ loss = String::Format(L"生命 −{0:0}",game.impactDamage);
        if (game.impactBlock > 0) loss = String::Format(L"護甲 −{0:0}",game.impactBlock)
            + (game.impactDamage>0 ? L"  " + loss : String::Empty);
        float x = Math::Max(29.0f,Math::Min(775.0f-g->MeasureString(loss,bodyFont).Width,player.X-44.0f));
        float y = Math::Max(228.0f,player.Y-82+u*18);
        draw_text(g,loss,bodyFont,Color::Black,x+1,y+1);
        draw_text(g,loss,bodyFont,c,x,y);
    }
    if(game.darkFlash>0){
        float fade=Math::Min(1.0f,game.darkFlash*3.0f);
        for(int j=0;j<GameSession::EnemyCount;j++){
            if(game.blastLoss[j]<=0) continue;
            PointF h=screen_point(game.hitX[j],game.hitY[j]);
            String^ dmg=String::Format(L"暗爆  −{0:0}",game.blastLoss[j]);
            float tx=Math::Max(30.0f,Math::Min(773.0f-g->MeasureString(dmg,headingFont).Width,h.X-45));
            float ty=Math::Max(229.0f,h.Y-102+game.darkFlash*36-26*(j%2));
            draw_text(g,dmg,headingFont,Color::FromArgb((int)(255*fade),Color::Black),tx+2,ty+2);
            draw_text(g,dmg,headingFont,Color::FromArgb((int)(255*fade),255,165,252),tx,ty);
        }
    }
    draw_defeated(g);
    if((game.phase==0 || game.phase==GameSession::DeathPhase) && game.health()>0) draw_vitals(g,player);

    if(finishing()) draw_finish(g,arena,player);
    g->Restore(saved);
    Pen^ border = gcnew Pen(Color::FromArgb(48, 71, 95), 1.0f);
    g->DrawRectangle(border, arena);
    delete border;
    if (game.boss_stage() && battleView) draw_dragon_panel(g);
    else draw_range_legend(g);
}

}
