#include "Form1.h"

GameSession game;

namespace CppCLRWinFormsProject {

// 執行階段才初始化遊戲；Designer 不讀圖片、不啟動 Timer、不改選卡面板。
System::Void Form1::Form1_Load(System::Object^ sender, System::EventArgs^ e)
{
    if (this->DesignMode || System::ComponentModel::LicenseManager::UsageMode ==
        System::ComponentModel::LicenseUsageMode::Designtime) return;
    if (runtimeReady) return;
    titleFont = gcnew System::Drawing::Font(L"Microsoft JhengHei UI", 18.0f, System::Drawing::FontStyle::Bold);
    headingFont = gcnew System::Drawing::Font(L"Microsoft JhengHei UI", 12.0f, System::Drawing::FontStyle::Bold);
    bodyFont = gcnew System::Drawing::Font(L"Microsoft JhengHei UI", 10.0f);
    smallFont = gcnew System::Drawing::Font(L"Microsoft JhengHei UI", 9.0f);
    gameToolTip = gcnew System::Windows::Forms::ToolTip(this->components);
    gameToolTip->InitialDelay = 450;
    gameToolTip->ReshowDelay = 100;
    gameToolTip->AutoPopDelay = 20000;
    gameToolTip->ShowAlways = true;
    statusTitleLabel->MouseEnter+=gcnew EventHandler(this,&Form1::show_build_details);
    hpLabel->MouseEnter+=gcnew EventHandler(this,&Form1::show_build_details);
    armorLabel->MouseEnter+=gcnew EventHandler(this,&Form1::show_build_details);
    lightningLabel->MouseEnter+=gcnew EventHandler(this,&Form1::show_build_details);
    darkLabel->MouseEnter+=gcnew EventHandler(this,&Form1::show_build_details);
    stageLabel->MouseEnter+=gcnew EventHandler(this,&Form1::show_enemy_details);
    arenaHelpLabel->MouseEnter+=gcnew EventHandler(this,&Form1::show_enemy_details);

    appTitleLabel->Width=164;
    artButton->Visible=false;
    artButton->TabStop=false;
    legendFont=gcnew System::Drawing::Font(L"Microsoft JhengHei UI",11.0f,System::Drawing::FontStyle::Regular);
    fusionStrip->Cursor=System::Windows::Forms::Cursors::Hand;
    fusionStrip->MouseClick+=gcnew MouseEventHandler(this,&Form1::fusion_click);
    fusionStrip->Paint+=gcnew PaintEventHandler(this,&Form1::paint_fusions);
    Button^ book=gcnew Button();
    book->SetBounds(305,15,130,36);
    book->Text=L"我的卡牌  C";
    book->Font=bodyFont;
    book->BackColor=Color::FromArgb(29,72,83);
    book->ForeColor=Color::White;
    book->FlatStyle=System::Windows::Forms::FlatStyle::Flat;
    book->Click+=gcnew EventHandler(this,&Form1::open_cards);
    this->Controls->Add(book);
    book->BringToFront();
    stateLabel->SetBounds(744,58,148,24);
    demoButton=gcnew Button();
    demoButton->SetBounds(742,22,143,38);
    demoButton->Font=bodyFont;
    demoButton->FlatStyle=System::Windows::Forms::FlatStyle::Flat;
    demoButton->TabStop=false;
    demoButton->Click+=gcnew EventHandler(this,&Form1::demo_click);
    this->Controls->Add(demoButton);
    demoButton->BringToFront();
    set_detail(demoButton,L"演示模式開啟時，生命最低為 1。重開本局保留設定，再按一次關閉。");
    boostButton=gcnew Button();
    boostButton->SetBounds(450,54,274,31);
    boostButton->FlatStyle=System::Windows::Forms::FlatStyle::Flat;
    boostButton->Font=bodyFont;
    boostButton->TabStop=false;
    boostButton->Paint+=gcnew PaintEventHandler(this,&Form1::disabledButton_Paint);
    boostButton->Click+=gcnew EventHandler(this,&Form1::boost_click);
    this->Controls->Add(boostButton);
    boostButton->BringToFront();
    set_detail(boostButton,L"本局三元素補到 5 級，未選的進化採第一項，暗爆至少補到 5 發、冷卻 2 秒。保留已選分支與更高等級。");
    firstDragon=challenge_button(24);
    secondDragon=challenge_button(662);
    extrasButton=shop_control(189,L"進階商店");
    choicePanel->Paint+=gcnew PaintEventHandler(this,&Form1::result_paint);
    eventPanel=gcnew EventPanel(titleFont,headingFont,bodyFont);
    eventPanel->Bounds=choicePanel->Bounds;
    eventPanel->options[0]->Click+=gcnew EventHandler(this,&Form1::electricButton_Click);
    eventPanel->options[1]->Click+=gcnew EventHandler(this,&Form1::frostButton_Click);
    eventPanel->options[2]->Click+=gcnew EventHandler(this,&Form1::darkButton_Click);
    this->Controls->Add(eventPanel);
    set_detail(burstButton, L"按 E 或點一下，消耗 1 次暗爆，命中紫圈內的所有敵人。\r\n命中後冷卻 5 秒，DEMO 強化後 2 秒。沒有目標時保留次數。");

    set_detail(lockLabel, L"左鍵或右鍵點擊戰場即可移動，點到怪物也會移動。射程內自動普攻。");
    load_game_images();
    load_relic_icons();
    hpLabel->Font=headingFont;
    hpLabel->TextAlign=System::Drawing::ContentAlignment::MiddleCenter;
    armorLabel->Font=headingFont;
    armorLabel->TextAlign=System::Drawing::ContentAlignment::MiddleCenter;
    statusPanel->Paint+=gcnew PaintEventHandler(this,&Form1::paint_meters);
    electricButton->ImageAlign=System::Drawing::ContentAlignment::MiddleLeft;
    frostButton->ImageAlign=System::Drawing::ContentAlignment::MiddleLeft;
    darkButton->ImageAlign=System::Drawing::ContentAlignment::MiddleLeft;
    game.difficulty_menu((unsigned)System::Environment::TickCount);
    runtimeReady = true;
    setup_display();
    timer1->Start();
    this->Invalidate();
}

// 一、圖片：可選擇放入 Assets，不放圖片也能正常遊玩。
Image^ Form1::load_one_image(String^ filename)
{
    Image^ original = nullptr;
    Image^ copy = nullptr;
    try
    {
        String^ path = Path::Combine(Path::Combine(Application::StartupPath, L"Assets"), filename);
        if (File::Exists(path))
        {
            original = Image::FromFile(path);
            copy = gcnew Bitmap(original);
        }
    }
    catch (System::Exception^) { copy = nullptr; }
    finally { if (original != nullptr) delete original; }
    return copy;
}

// 只在載入或 F2 換圖時縮放、調色，繪圖時直接貼上快取。
Image^ Form1::prepare_sprite(Image^ source,int size,int tint)
{
    float factor=size/(float)Math::Max(source->Width,source->Height);
    int w=Math::Max(1,(int)(source->Width*factor));
    int h=Math::Max(1,(int)(source->Height*factor));
    Bitmap^ result=gcnew Bitmap(w,h);
    Graphics^ canvas=Graphics::FromImage(result);
    try {
        canvas->InterpolationMode=InterpolationMode::HighQualityBicubic;
        canvas->PixelOffsetMode=PixelOffsetMode::Half;
        if(tint==0) canvas->DrawImage(source,Rectangle(0,0,w,h));
        else {
            System::Drawing::Imaging::ColorMatrix^ map = gcnew System::Drawing::Imaging::ColorMatrix();
            map->Matrix00 = tint==1 ? 0.32f : 0.78f;
            map->Matrix01 = tint==1 ? 0.62f : 0.12f;
            map->Matrix02 = 0.93f;
            map->Matrix11 = 0.58f;
            map->Matrix22 = 0.55f;
            System::Drawing::Imaging::ImageAttributes^ attr = gcnew System::Drawing::Imaging::ImageAttributes();
            attr->SetColorMatrix(map);
            try {
                canvas->DrawImage(source,Rectangle(0,0,w,h),0,0,source->Width,source->Height,GraphicsUnit::Pixel,attr);
            }
            finally { delete attr; }
        }
    }
    finally { delete canvas; }
    return result;
}

void Form1::load_actor_images()
{
    if(actors==nullptr) actors=gcnew array<Image^>(ActorArt::Count+2);
    for(int slot=0;slot<ActorArt::Count;++slot){
        Image^ source=ActorArt::load(slot);
        int kind=slot-1;
        int size=slot==ActorArt::Player?44:slot==ActorArt::Boss?96:(kind==3 || kind==8 || kind==9)?46:38;
        int variants=slot==ActorArt::Boss?3:1;
        for(int tint=0;tint<variants;++tint){
            Image^ prior=actors[slot+tint];
            actors[slot+tint]=source==nullptr?nullptr:prepare_sprite(source,size,tint);
            if(prior!=nullptr) delete prior;
        }
        if(source!=nullptr) delete source;
    }
}

void Form1::load_game_images()
{
    load_actor_images();
    images = gcnew array<Image^>(5);
    images[1] = load_one_image(L"enemy.png");
    images[2] = load_one_image(L"orb-lightning.png");
    images[3] = load_one_image(L"orb-frost.png");
    images[4] = load_one_image(L"orb-dark.png");
    System::Drawing::Icon^ original = nullptr;
    try
    {
        String^ path = Path::Combine(Path::Combine(Application::StartupPath, L"Assets"), L"application.ico");
        if (File::Exists(path))
        {
            original = gcnew System::Drawing::Icon(path);
            loadedIcon = safe_cast<System::Drawing::Icon^>(original->Clone());
            this->Icon = loadedIcon;
        }
    }
    catch (System::Exception^) { loadedIcon = nullptr; }
    finally { if (original != nullptr) delete original; }
}

// 二、Timer：固定每 50ms 呼叫遊戲更新。選卡及暫停由 GameSession 檢查。
System::Void Form1::timer1_Tick(System::Object^ sender, System::EventArgs^ e)
{
    if(!runtimeReady) return;
    if(finishing()){
        ++finishTick;
        if(finishTick==28 || finishTick==36) refresh_game_ui();
        else if(finishTick>28) reveal_result();
        this->Invalidate();
        return;
    }
    if(game.phase==GameSession::DeathPhase){
        game.update(0.05f);
        if(game.phase!=GameSession::DeathPhase) refresh_game_ui();
        this->Invalidate();
        return;
    }
    if(game.phase!=0 || game.paused) return;
    int seconds=(int)game.elapsed;
    float previousHealth=game.health();
    game.update(0.05f);
    if (game.health()<previousHealth) hurtTicks=5;
    else if (hurtTicks>0) --hurtTicks;
    // 戰鬥中只改會變動的欄位。進入選單或結算時才重排控制項。
    if(game.phase==0){
        refresh_battle_hud();
        if(seconds!=(int)game.elapsed){
            refresh_footer();
            refresh_relics();
        }
    }else refresh_game_ui();
    this->Invalidate();
}

void Form1::set_detail(System::Windows::Forms::Control^ control, String^ text)
{
    if (gameToolTip == nullptr) return;
    if (!String::Equals(gameToolTip->GetToolTip(control), text))
        gameToolTip->SetToolTip(control, text);
}

}
