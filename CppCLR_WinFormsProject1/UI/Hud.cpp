#include "../Form1.h"

namespace CppCLRWinFormsProject {

// 戰鬥和商店共用雙色名稱，兩個字分別對應上方元素。
void Form1::draw_fusion(Graphics^ g,int i,float x,float y,bool compact)
{
    String^ name=i==0?L"霜電":i==1?L"雷蝕":L"寒蝕";
    Color left=i==1?electric():frost();
    Color right=i==0?electric():purple();
    int rank=i==0?game.frost_lightning_level():i==1?game.lightning_dark_level():game.frost_dark_level();
    String^ value=String::Format(L"{0}",rank);
    Color ink=rank>0?Color::White:muted();
    float mid=x+39.0f;
    if(!compact){
        int start=(int)x;
        int alpha=rank>0?255:100;
        fill_rectangle(g,rank>0?Color::FromArgb(33,56,80):Color::FromArgb(14,25,41),Rectangle(start,3,78,80));
        fill_rectangle(g,Color::FromArgb(alpha,left),Rectangle(start,3,39,4));
        fill_rectangle(g,Color::FromArgb(alpha,right),Rectangle(start+39,3,39,4));
    }
    float width=g->MeasureString(name,headingFont).Width;
    float step=headingFont->SizeInPoints*g->DpiY/72.0f;
    float first=compact?x:mid-width/2.0f;
    draw_text(g,name->Substring(0,1),headingFont,left,first,y);
    draw_text(g,name->Substring(1,1),headingFont,right,first+step,y);
    if(compact){
        draw_text(g,value,headingFont,ink,first+step*2+6,y);
        return;
    }
    draw_text(g,value,titleFont,ink,mid-g->MeasureString(value,titleFont).Width/2.0f,29.0f);
    String^ hint=i==0?L"回盾":i==1?L"追傷":L"持續增傷";
    draw_text(g,hint,smallFont,ink,mid-g->MeasureString(hint,smallFont).Width/2.0f,60.0f);
}

void Form1::paint_fusions(Object^ sender, PaintEventArgs^ e)
{
    if(!runtimeReady) return;
    e->Graphics->ScaleTransform(viewScale,viewScale);
    for(int i=0;i<3;i++) draw_fusion(e->Graphics,i,86.0f*i,8.0f,false);
}

void Form1::fusion_click(Object^ sender, MouseEventArgs^ e)
{
    int x=(int)(e->X/viewScale);
    if(e->Button!=System::Windows::Forms::MouseButtons::Left || x<0 || x>=250 || x%86>=78) return;
    open_fusions(x/86);
}

// 顯示當前配置的實際數值。下一級只比較融合本身，不假設未來會抽到哪張牌。
void Form1::fusion_row(Form^ view, int index, bool selected)
{
    String^ name;
    String^ pair;
    String^ action;
    String^ value;
    String^ detail;
    String^ next;
    Color tone;
    int rank;
    if(index==0)
    {
        name=L"霜電";
        pair=L"冰 ＋ 電";
        tone=cyan();
        rank=game.frost_lightning_level();
        action=String::Format(L"電圈造成傷害時持續回盾，每級每 5 秒回 {0:0} 點，最多 9 點。命中多隻不加倍。",game.frost_rate_for(1)*5);
        value=String::Format(L"每 5 秒回盾  {0:0}",game.frost_rate()*5);
        float rate=game.frost_rate_for(rank+1);
        next=String::Format(L"下一級  {0:0} / 5 秒",rate*5);
        if(rank>0 && rate<=game.frost_rate()) next=L"已達上限  9 / 5 秒";
        detail=String::Format(L"目前護盾 {0:0}，霜電最多回到 {1:0}。",(int)Math::Ceiling(game.armor()),game.frost_limit());
        if(rank==0) detail=L"先各推出一顆冰球和電球。單靠普攻無法觸發回盾。";
        else if(game.armor()>=game.frost_limit()) detail+=L"  已達回盾上限。";
    }
    else if(index==1)
    {
        name=L"雷蝕";
        pair=L"電 ＋ 黑";
        tone=electric();
        rank=game.lightning_dark_level();
        action=L"普攻後目標仍存活，就追加一次元素傷害。";
        float multiplier=game.elemental_damage_multiplier();
        if(game.boss_stage() && game.dragon==GameSession::Glacier && game.breathLeft>0) multiplier*=1.5f;
        float per=game.fusionAttackDamage*multiplier;
        value=String::Format(L"每次普攻  +{0:0} 傷害",rank*per);
        next=String::Format(L"下一級  +{0:0}",(rank+1)*per);
        detail=String::Format(L"每級基礎 +{0:0}，目前倍率 {1:0}%。不含其他追加效果。",game.fusionAttackDamage,multiplier*100);
    }
    else
    {
        name=L"寒蝕";
        pair=L"冰 ＋ 黑";
        tone=purple();
        rank=game.frost_dark_level();
        action=String::Format(L"有盾時普攻，每級讓 {0:0} 秒內的持續傷害提高 {1:0}%，不增加傷害次數。",game.dotDuration,100.0f*game.fusionDotBonus);
        value=String::Format(L"持續傷害  +{0:0}%",100.0f*rank*game.fusionDotBonus);
        next=String::Format(L"下一級  +{0:0}%",100.0f*(rank+1)*game.fusionDotBonus);
        if(game.armor()>0)
            detail=String::Format(L"普攻打出 10 點時，後續共造成 {0:0} 點持續傷害（含加成）。",10.0f*game.effective_dot_ratio());
        else detail=L"目前沒有護盾，無法附加持續傷害。取得護盾後即可觸發。";
    }
    Panel^ tile=gcnew Panel();
    tile->SetBounds(20,91+index*129,792,120);
    tile->BackColor=selected?Color::FromArgb(36,60,84):Color::FromArgb(20,35,53);
    view->Controls->Add(tile);
    Label^ edge=book_label(tile,String::Empty,0,0,selected?6:2,120,bodyFont,tone);
    edge->BackColor=selected?tone:muted();
    book_label(tile,name,20,11,115,35,titleFont,tone);
    book_label(tile,pair,22,48,113,28,bodyFont,Color::White);
    String^ level=rank>0?String::Format(L"Lv. {0}",rank):L"未啟用";
    book_label(tile,level,22,78,113,28,headingFont,rank>0?tone:muted());
    book_label(tile,action,143,8,642,30,bodyFont,Color::White);
    book_label(tile,value,143,42,310,32,headingFont,tone);
    book_label(tile,next,466,42,312,32,headingFont,Color::White);
    book_label(tile,detail,143,79,640,30,bodyFont,Color::FromArgb(193,211,228));
}

void Form1::open_fusions(int selected)
{
    if(!runtimeReady || finishing() || selected<0 || selected>2) return;
    bool running=timer1->Enabled;
    timer1->Stop();
    gameToolTip->Active=false;
    Form^ view=gcnew Form();
    try
    {
        view->Text=L"Orb Rogue   /   元素融合";
        view->StartPosition=FormStartPosition::CenterParent;
        view->FormBorderStyle=System::Windows::Forms::FormBorderStyle::FixedDialog;
        view->MaximizeBox=false;
        view->MinimizeBox=false;
        view->ClientSize=Drawing::Size(832,544);
        view->BackColor=Color::FromArgb(12,23,37);
        book_label(view,L"元素融合",20,12,200,38,titleFont,Color::White);
        book_label(view,String::Format(L"電 Lv.{0}      冰 Lv.{1}      黑 Lv.{2}",game.lightningStacks,game.frostStacks,game.darkStacks),238,16,433,32,headingFont,cyan());
        book_label(view,L"每組融合取兩種元素中較低的等級。任一方為 0 級時，該組暫不生效。",21,51,781,28,bodyFont,muted());
        for(int i=0;i<3;i++) fusion_row(view,i,i==selected);
        String^ resonance=L"三相共鳴〔唯一牌〕  /  電、冰、黑都達 2 級時，元素傷害 +10%。";
        if(game.cardCopies[10]>0){
            if(game.resonance_progress()==3) resonance=L"三相共鳴已生效  /  元素傷害 +10%，融合等級不變。";
            else resonance=String::Format(L"三相共鳴  /  已有 {0}/3 種元素達到 2 級，全部達標後元素傷害 +10%。",game.resonance_progress());
        }
        book_label(view,resonance,21,478,790,26,bodyFont,cyan());
        int rank=selected==0?game.frost_lightning_level():selected==1?game.lightning_dark_level():game.frost_dark_level();
        String^ need=String::Empty;
        if(selected!=2 && game.lightningStacks==rank) need+=L"電 ";
        if(selected!=1 && game.frostStacks==rank) need+=L"冰 ";
        if(selected!=0 && game.darkStacks==rank) need+=L"黑 ";
        String^ hint=String::Format(L"所選融合升至 {0} 級還需提升：{1}  /  下一級數值依目前倍率估算。",rank+1,need);
        book_label(view,hint,21,506,790,26,bodyFont,muted());
        Button^ back=gcnew Button();
        back->Text=L"返回  Esc";
        back->DialogResult=System::Windows::Forms::DialogResult::Cancel;
        back->SetBounds(682,14,130,37);
        back->BackColor=Color::FromArgb(26,86,96);
        back->ForeColor=Color::White;
        back->FlatStyle=System::Windows::Forms::FlatStyle::Flat;
        view->Controls->Add(back);
        view->CancelButton=back;
        view->ShowDialog(this);
    }
    finally
    {
        delete view;
        gameToolTip->Active=true;
        heldChoices=0;
        burstKeyHeld=false;

        if(running && runtimeReady) timer1->Start();
    }
}

bool Form1::low_health()
{
    return game.health()>0 && game.health()<=game.current_max_hp()*0.30f;
}

// 兩條共用最大生命刻度。超過一條的護盾先扣最上層，完整層數另列。
void Form1::draw_meter(Graphics^ g, int x, int y, int w, int h, bool shield)
{
    float maximum=Math::Max(1.0f,game.current_max_hp());
    float amount=shield ? game.armor() : game.health();
    bool extra=shield && amount>maximum;
    if(extra) amount-=maximum*((int)Math::Ceiling(amount/maximum)-1);
    int width=amount>0 ? Math::Max(1,Math::Min(w,(int)Math::Ceiling(w*amount/maximum))) : 0;
    Color ink=shield ? Color::FromArgb(56,195,255) : Color::FromArgb(255,76,98);
    Color frame=shield?Color::FromArgb(57,109,151):Color::FromArgb(135,63,80);
    if (!shield && (low_health() || hurtTicks>0)) frame=Color::FromArgb(255,197,140);
    fill_rectangle(g,frame,Rectangle(x-1,y-1,w+2,h+2));
    fill_rectangle(g,extra?Color::FromArgb(22,102,159):Color::FromArgb(8,17,31),Rectangle(x,y,w,h));
    if(width>0)
    {
        fill_rectangle(g,ink,Rectangle(x,y,width,h));
        fill_rectangle(g,Color::FromArgb(94,255,255,255),Rectangle(x,y,width,Math::Max(1,h/5)));
    }
    if(w>100)
        for(int i=1;i<10;i++) fill_rectangle(g,Color::FromArgb(95,6,16,28),Rectangle(x+w*i/10,y,2,h));
}

void Form1::paint_meters(Object^ sender, PaintEventArgs^ e)
{
    if (!runtimeReady) return;
    e->Graphics->ScaleTransform(viewScale,viewScale);
    draw_meter(e->Graphics,19,54,248,19,false);
    draw_meter(e->Graphics,19,116,248,19,true);
}

void Form1::draw_vitals(Graphics^ g, PointF player)
{
    int x=Math::Max(29,Math::Min(695,(int)player.X-42));
    int y=(int)player.Y-49;
    if (y<230) y=(int)player.Y+30;
    fill_rectangle(g,Color::FromArgb(212,5,11,23),Rectangle(x-3,y-3,90,23));
    draw_meter(g,x,y,84,8,false);
    draw_meter(g,x,y+11,84,6,true);
    if(low_health() || hurtTicks>0)
    {
        int alpha=hurtTicks>0?175:105;
        Pen^ edge=gcnew Pen(Color::FromArgb(alpha,255,64,78),hurtTicks>0?7.0f:4.0f);
        g->DrawRectangle(edge,Rectangle(26,226,755,451));
        delete edge;
    }
}

void Form1::show_difficulty()
{
    stateLabel->Text=L"選擇難度";
    stageLabel->Text=L"新冒險";
    arenaHelpLabel->Text=L"按 1 或 2，或點擊難度按鈕";
    choiceTitle->Text=L"選擇冒險難度";
    choiceHelp->Font=screenFonts[layoutCount+0];
    choiceHelp->Text=L"選擇適合你的冒險節奏。";
    electricButton->Text=L"1    普通";
    frostButton->Text=L"2    困難";
    electricButton->Enabled=true;
    frostButton->Enabled=true;
    electricButton->BackColor=Color::FromArgb(31,81,97);
    frostButton->BackColor=Color::FromArgb(125,56,52);
    electricDescription->Text=L"熟悉元素球，試試不同的卡牌組合。";
    frostDescription->Text=L"考驗你的走位與出手時機。";
    darkDescription->Text=String::Empty;
    darkDescription->Visible=false;
    electricDescription->ForeColor=cyan();
    frostDescription->ForeColor=Color::LightSalmon;
    darkDescription->ForeColor=electric();
    darkButton->Visible=false;
    set_detail(electricButton,String::Empty);
    set_detail(frostButton,String::Empty);
    set_detail(electricDescription,String::Empty);
    set_detail(frostDescription,String::Empty);
    set_detail(darkDescription,String::Empty);
    choiceHintLabel->Text=String::Empty;
}

String^ Form1::combat_time()
{
    int seconds = Math::Max(0, (int)Math::Floor((double)game.elapsed));
    return String::Format(L"{0:00}:{1:00}", seconds / 60, seconds % 60);
}

String^ Form1::stage_name()
{
    if (game.boss_stage()) return L"第三關";
    if (game.stage == 2) return L"第二關";
    return L"第一關";
}

// 系統停用文字在深色底上接近黑色。只補繪按鈕內側，保留原生停用與焦點行為。
System::Void Form1::disabledButton_Paint(System::Object^ sender, PaintEventArgs^ e)
{
    Button^ button = safe_cast<Button^>(sender);
    if (button->Enabled) return;
    Rectangle area(2, 2, button->Width - 4, button->Height - 4);
    fill_rectangle(e->Graphics, button->BackColor, area);
    TextRenderer::DrawText(e->Graphics, button->Text, button->Font, area, button==boostButton ? cyan() : Color::FromArgb(165,173,199),
        TextFormatFlags::HorizontalCenter | TextFormatFlags::VerticalCenter | TextFormatFlags::SingleLine);
}

void Form1::refresh_combat_controls()
{

    bool ready = game.can_trigger_dark();
    burstButton->Enabled = ready;
    if(game.darkCooldown>0)
        burstButton->Text=String::Format(L"E   暗爆 × {0}    /    冷卻 {1} 秒",game.pendingDark,(int)Math::Ceiling((double)game.darkCooldown));
    else burstButton->Text=String::Format(L"E    黑球引爆  × {0}", game.pendingDark);
    burstButton->BackColor = ready ? Color::FromArgb(95,57,156) : Color::FromArgb(42,38,63);
    burstButton->FlatAppearance->BorderColor = ready ? purple() : Color::FromArgb(90,76,119);

    int i = game.approachTarget;
    if (game.phase != 0 || !game.enemy_spawned(i) || !game.enemies[i].enable)
        lockLabel->Text = L"左右鍵移動  /  自動攻擊";
    else
    {
        bool close = game.enemy_distance(i) <= game.attackRange;

        lockLabel->Text = enemy_name(i) + (close ? L"  ·  普攻範圍內" : L"  ·  點擊靠近");
        lockLabel->ForeColor = close ? cyan() : electric();
    }
}

String^ Form1::dark_status()
{
    if (game.phase != 0) return L"球位滿後推入新球，最左球發動。";
    if (game.paused) return L"已暫停，黑球的次數與蓄能會保留。";
    if (game.darkCooldown > 0 && game.pendingDark > 0) return L"暗爆冷卻中，剩餘次數已保留。";
    if (game.darkFlash > 0 && !game.pendingDark) return L"暗爆已施放";
    if(!game.pendingDark) return L"左鍵或右鍵移動   /   E 暗爆";

    int count = game.dark_targets();
    if (!count) return L"紫圈內沒有敵人，保留暗爆。";
    return String::Format(L"可命中 {0} 名敵人    ·    按 E 引爆一發", count);

}

void Form1::refresh_battle_hud()
{
    String^ stageText;
    if (game.boss_stage()) stageText = L"第三關  ·  " + dragon_name(game.dragon);
    else stageText = String::Format(stage_name() + L" · {0}/{1} 波 · 擊敗 {2}/5",
        game.wave_number(), game.stage_wave_count(), game.kills);
    stageLabel->Text=game.hard?L"困難 · "+stageText:stageText;
    stageLabel->ForeColor = game.boss_stage() ? dragon_color() : cyan();
    footerLabel->Visible = !(game.boss_stage() && game.phase == 0);
    if (game.phase == 1)
    {
        if (game.openingChoice) stateLabel->Text = L"開局選卡中";
        else stateLabel->Text = L"清波選卡中";
    }
    else if (game.phase == 2) stateLabel->Text = L"三關通關";
    else if (game.phase == 3) stateLabel->Text = L"挑戰結束";
    else if (game.paused) stateLabel->Text = L"已暫停";
    else if (game.boss_stage()) stateLabel->Text = game.breathLeft > 0 ? L"首領蓄力中" : L"最終決戰";
    else stateLabel->Text = L"戰鬥進行中";
    if (game.phase==GameSession::DifficultyPhase) hurtTicks=0;
    hpLabel->ForeColor=low_health()?Color::FromArgb(255,105,113):Color::FromArgb(255,178,177);
    hpLabel->Text=String::Format(L"生命  {0} / {1}",(int)Math::Ceiling(game.health()),(int)Math::Ceiling(game.current_max_hp()));
    if (low_health()) hpLabel->Text+=L"   危急";
    armorLabel->Text=String::Format(L"護盾  {0:0}",(int)Math::Ceiling(game.armor()));
    if (game.armor()>game.current_max_hp())
        armorLabel->Text+=String::Format(L"   +{0} 條",(int)Math::Ceiling(game.armor()/game.current_max_hp())-1);
    statusPanel->Invalidate(Rectangle(px(15),px(50),px(255),px(90)));
    waveLabel->Text = game.boss_stage() ? L"決戰  /  擊敗首領" :
        String::Format(L"第 {0} 波  /  剩餘 {1} 隻", game.wave_number(), game.wave_alive_count());
    // 層數、融合等級與有效傷害由核心計算；表單只負責顯示。
    lightningLabel->Text = String::Format(L"電圈 {0} 層 / {1:0} DPS",
        game.lightningStacks, game.effective_lightning_dps());
    String^ darkText = String::Format(L"黑 Lv.{0}  /  待爆 {1}", game.darkStacks, game.pendingDark);
    if (game.pendingDark > 0)
        darkText += String::Format(L"  /  傷害 {0:0}", game.effective_dark_damage());
    darkLabel->Text=darkText;
    refresh_encounter_ui();
    refresh_combat_controls();
}

void Form1::refresh_footer()
{
    footerLabel->Text = String::Format(
        L"戰鬥 {0}    /    左右鍵移動    /    F11 全螢幕    /    E 暗爆    /    SPACE 暫停    /    R 重開\r\n白圈是你的判定範圍。避開彈頭與地面預警，尾跡不會造成傷害。", combat_time());
}

void Form1::refresh_game_ui()
{
    if (!runtimeReady) return;
    sync_demo();
    if(game.phase==GameSession::DeathPhase){
        pauseButton->Enabled=false;
        choicePanel->Visible=false;
        refresh_battle_hud();
        stateLabel->Text=game.boss_stage()?L"首領已擊敗":L"本波已清除";
        this->Invalidate();
        return;
    }
    int outcome=(game.phase==2 || game.phase==3)?game.phase:0;
    if(finishPhase!=outcome){finishPhase=outcome;finishTick=0;}
    reveal_result();
    refresh_battle_hud();
    refresh_encounter_details();
    fusionStrip->Invalidate();
    choiceHintLabel->Text =
        L"從 24 張卡隨機提供 3 張，本次選項固定；普通牌可重複疊加，唯一牌只取得一次。\r\n舊球被推出後才增加元素層數；霜電、雷蝕、寒蝕可並存。停留卡片可查看詳情。";
    burstButton->Visible=game.phase==0;

    choiceHintLabel->Height=px(52);
    this->Invalidate(Rectangle(viewX+px(188),viewY+px(12),px(113),px(40)));
    refresh_build_tooltips();
    if (game.paused) pauseButton->Text = L"繼續";
    else pauseButton->Text = L"暫停";
    pauseButton->Enabled = game.phase == 0;

    refresh_relics();
    if (game.phase != 4)
    {
        extrasButton->Visible = false;
    }
    bool inEvent = game.phase == GameSession::EventPhase;
    statusPanel->Visible=!inEvent;
    arenaTitleLabel->Text=inEvent ? L"旅途" : L"戰場";
    if (inEvent)
    {
        stateLabel->Text=L"旅途事件";
        arenaHelpLabel->Text=L"每個事件只能選一次。確認後將前往商店，獲得的效果延續至本局結束。";
        choicePanel->Visible=false;
        if (!showingEvent) show_event();
        showingEvent=true;
        footerLabel->Text=L"旅途事件    /    1、2 選擇行動    /    3 略過    /    事件期間戰鬥暫停    /    R 重新開始";
        return;
    }
    if (showingEvent) { eventPanel->Visible=false; showingEvent=false; }
    bool drafting = game.phase == 5;
    bool shopping = game.phase == 4;
    bool leveling=game.phase==GameSession::EvolutionPhase;
    bool menu=game.phase==GameSession::DifficultyPhase;
    bool selecting = menu || leveling || game.phase == 1 || shopping || drafting;
    bool ended = game.phase == 2 || game.phase == 3;
    choicePanel->Visible = selecting || (ended && finishTick>=28);
    electricButton->Visible = selecting;
    frostButton->Visible = selecting;
    darkButton->Visible = selecting;
    electricDescription->Visible = selecting;
    frostDescription->Visible = selecting;
    darkDescription->Visible = selecting;
    electricDescription->Height = px(shopping ? 110 : 148);
    frostDescription->Height = electricDescription->Height;
    darkDescription->Height = electricDescription->Height;
    bool rematch=game.can_rematch();
    firstDragon->Visible=rematch;
    secondDragon->Visible=rematch;
    if(rematch){
        firstDragon->Text=L"挑戰  ·  "+dragon_name(game.other_dragon(0));
        secondDragon->Text=L"挑戰  ·  "+dragon_name(game.other_dragon(1));
    }
    endRestartButton->Visible = ended || shopping;
    endRestartButton->Location = Point(px(shopping && game.shopPage==0 ? 497 : 343),px(332));
    endRestartButton->Size = System::Drawing::Size(px(294),px(44));
    electricButton->Left = px(menu ? 177 : 24);
    frostButton->Left = px(menu ? 513 : 344);
    electricDescription->Left = px(menu ? 189 : 36);
    frostDescription->Left = px(menu ? 525 : 356);
    electricButton->Image=nullptr;
    frostButton->Image=nullptr;
    darkButton->Image=nullptr;
    if(menu) show_difficulty();
    else if(leveling) show_evolution();
    else if (drafting)
    {
        stateLabel->Text = L"選擇遺物";
        choiceTitle->Text = game.openingChoice ? L"起始遺物  ·  三選一" : L"精英寶藏  ·  第二件遺物";
        choiceHelp->Text = String::Format(L"本輪有 {0}% 機會出現一件傳說遺物。金色遺物的加成與代價會同時生效，持續到本局結束。",game.legend_chance());
        choiceHintLabel->Text = L"滑鼠移到左上角的遺物圖示，可查看已取得的效果。重新開始會清除遺物。";
        relic_button(electricButton, electricDescription, 0);
        relic_button(frostButton, frostDescription, 1);
        relic_button(darkButton, darkDescription, 2);
    }
    else if (shopping) show_shop();
    else if (selecting)
    {
        choiceHelp->Font = screenFonts[layoutCount+0];
        // 只讀取核心已抽好的 offeredCards；畫面更新不會刷新或重抽選項。
        refresh_offer(electricButton, electricDescription, 0);
        refresh_offer(frostButton, frostDescription, 1);
        refresh_offer(darkButton, darkDescription, 2);
        if (game.openingChoice) choiceTitle->Text = L"開局選牌・選擇起手組合";
        else choiceTitle->Text = L"本波結束・選擇一張卡牌";
    }
    else if (ended)
    {
        // 結算固定三個短行，以 9pt 放進既有的 50px 高 Label。
        choiceHelp->Font = screenFonts[layoutCount+2];
        endRestartButton->Text = L"重新開始 / R";
        choiceHintLabel->Text = rematch ? L"換龍挑戰  /  回滿生命，保留卡牌、遺物與元素等級。戰鬥時間和傷害持續累計。" : L"按 R 重新開始冒險。";
        if (game.phase == 2) choiceTitle->Text = dragon_name(game.dragon) + L"已倒下  ·  三關通關！";
        else choiceTitle->Text = L"這次冒險結束了";
        String^ result = String::Format(stage_name() + L"  第 {0}/{1} 波", game.wave_number(), game.stage_wave_count());
        if (game.boss_stage()) result = String::Format(L"第三關  ·  閃避大招 {0} 次", game.dodges);
        if(game.hard) choiceTitle->Text=L"困難  ·  "+choiceTitle->Text;
        choiceHelp->Text = String::Format(L"{0} / 累計戰鬥 {1} / 本關擊敗 {2}/{3}\r\n",
            result, combat_time(), game.kills, game.stage_enemy_count());
        choiceHelp->Text += String::Format(L"取得 {0} 張卡牌 / 剩餘 {1} 金\r\n", acquired_card_count(), game.gold());
        choiceHelp->Text += String::Format(L"剩餘生命 {0:0}/{1:0} / 護甲 {2:0}",
            (int)Math::Ceiling(game.health()), (int)Math::Ceiling(game.current_max_hp()), (int)Math::Ceiling(game.armor()));
    }
    if (game.phase == 1)
    {
        if (game.kills == 5)
        {
            choiceTitle->Text = L"擊敗精英  ·  選擇一張卡牌";
            choiceHelp->Text = game.stage == 1 ? L"選卡後必定遇到一件旅途事件，接著前往旅人商店。" : L"前往決戰商店前必有一件旅途事件。商店會揭曉本局的隨機首領。";
        }
        else
        {
            int wave = game.openingChoice ? 1 : game.wave_number() + 1;
            choiceHelp->Text = String::Format(L"第 {0} 波預告    {1}\r\n舊球被推出時增加等級，破甲、引爆和換關都會保留等級。", wave, wave_preview(game.stage,wave));
            if (wave == 3) choiceHelp->Text = elite_forecast(4) + L"\r\n" + skill_text(game.enemy_kind(4));
            if (wave <= 2)
            {
                int first = (wave-1)*2;
                int a = game.enemy_kind(first), b = game.enemy_kind(first+1);
                choiceHintLabel->Text = kind_name(a) + L"  /  " + skill_text(a) + L"\r\n" +
                    kind_name(b) + L"  /  " + skill_text(b);
            }
        }
    }
    if(game.phase==1)
        choiceTitle->Text+=String::Format(L"      電 Lv.{0}    冰 Lv.{1}    黑 Lv.{2}",game.lightningStacks,game.frostStacks,game.darkStacks);
    if (choicePanel->Visible) {choicePanel->BringToFront();choicePanel->Invalidate();}
    if(menu) footerLabel->Text=L"1  普通    /    2  困難    /    每次重新開始可重選難度";
    else if (game.phase == 0 && game.paused)
        footerLabel->Text = String::Format(L"戰鬥 {0} / 已暫停，敵彈與效果計時都停止 / SPACE 繼續 / R 重開", combat_time());
    else if(leveling) footerLabel->Text=L"進化選擇    /    1、2 選擇分支    /    戰鬥暫停";
    else if (drafting)
        footerLabel->Text = L"選擇遺物  /  戰鬥暫停  /  按 1、2、3 或點選遺物  /  R 重開";
    else if (shopping)
        footerLabel->Text = String::Format(L"戰鬥 {0}  /  商店內時間暫停  /  1、2、3 選擇商品  /  R 重新開始", combat_time());
    else if (selecting)
        footerLabel->Text = String::Format(L"戰鬥 {0} / 選卡時間不計入戰鬥，敵彈也暫停 / 1、2、3 選擇 / R 重開", combat_time());
    else if(finishing()){
        arenaHelpLabel->Text=L"空白鍵  ·  跳過過渡";
        footerLabel->Text=L"SPACE  查看結算    /    R  重新開始";
    }
    else if (ended)
        footerLabel->Text = L"R 重新開始    /    F2 查看角色與技能";
    else refresh_footer();
}

}
