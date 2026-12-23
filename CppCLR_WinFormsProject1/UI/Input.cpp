#include "../Form1.h"

namespace CppCLRWinFormsProject {

void Form1::sync_demo()
{
    bool boostReady=!game.demoBoost && game.phase!=2 && game.phase!=3 && game.phase!=GameSession::DeathPhase;
    boostButton->Enabled=boostReady;
    boostButton->BackColor=game.demoBoost?Color::FromArgb(47,73,75):Color::FromArgb(63,48,98);
    boostButton->ForeColor=Color::White;
    boostButton->Text=game.demoBoost?L"已強化  ·  暗爆冷卻 2 秒":L"DEMO 強化  ·  三系 Lv.5  /  暗爆 2 秒";
    bool active=game.demo_enabled();
    demoButton->Enabled=game.phase!=2 && game.phase!=3;
    demoButton->Text=active ? L"DEMO 開 · 保留 1 HP" : L"DEMO 演示 · 關";
    demoButton->BackColor=active ? Color::FromArgb(255,208,92) : Color::FromArgb(32,51,72);
    demoButton->ForeColor=active ? Color::FromArgb(22,28,39) : Color::White;
}

void Form1::boost_click(Object^ sender,EventArgs^ e)
{
    if(!runtimeReady) return;
    game.boost_demo();
    refresh_game_ui();
    this->Invalidate();
}

System::Void Form1::demo_click(System::Object^ sender, System::EventArgs^ e)
{
    if(!runtimeReady) return;
    game.toggle_demo();
    sync_demo();
    this->Invalidate();
}

// 三、三個按鈕代表本次選項的位置，不再固定代表某一種球。
System::Void Form1::electricButton_Click(System::Object^ sender, System::EventArgs^ e)
{
    select_offer(0);
}

System::Void Form1::frostButton_Click(System::Object^ sender, System::EventArgs^ e)
{
    select_offer(1);
}

System::Void Form1::darkButton_Click(System::Object^ sender, System::EventArgs^ e)
{
    select_offer(2);
}

void Form1::select_offer(int slot)
{
    if (!runtimeReady) return;
    if(game.phase==GameSession::DifficultyPhase) game.choose_difficulty(slot);
    else if(game.phase==GameSession::EvolutionPhase) game.evolve(slot);
    else if (game.phase == GameSession::EventPhase) game.choose_event(slot);
    else if (game.phase == 5) game.choose_relic(slot);
    else if (game.phase == 4) game.shop_select(slot);
    else game.choose_offer(slot);
    refresh_game_ui();
    this->Invalidate();
}

// 四、暫停與重新開始。
System::Void Form1::pauseButton_Click(System::Object^ sender, System::EventArgs^ e)
{
    if (!runtimeReady) return;
    if (game.phase == 0) game.paused = !game.paused;
    refresh_game_ui();
    this->Invalidate();
}

System::Void Form1::restartButton_Click(System::Object^ sender, System::EventArgs^ e)
{
    if (!runtimeReady) return;
    if (sender == endRestartButton && game.phase == 4)
    {
        if (game.shopPage != 0) game.shopPage = game.shopPage==4?3:0;
        else game.exit_store();
        refresh_game_ui();
        this->Invalidate();
        return;
    }
    game.difficulty_menu((unsigned)System::Environment::TickCount);
    refresh_game_ui();
    this->Invalidate();
}

System::Void Form1::artButton_Click(System::Object^, System::EventArgs^)
{
    if (!runtimeReady) return;
    bool resume = timer1->Enabled;
    timer1->Stop();
    ArtGallery^ gallery = nullptr;
    try
    {
        array<String^>^ names = gcnew array<String^>(ActorArt::Count);
        names[ActorArt::Player] = L"機械貓頭鷹";
        for (int k = 0; k < 10; ++k) names[ActorArt::enemySlot(k)] = kind_name(k);
        names[ActorArt::Boss] = L"三龍首領";
        gallery = gcnew ArtGallery(names);
        gallery->Icon = this->Icon;
        gallery->ShowDialog(this);
        load_actor_images();
        this->Invalidate();
    }
    finally
    {
        if (gallery != nullptr) delete gallery;
        if (resume && runtimeReady) timer1->Start();
    }
}

System::Void Form1::burstButton_Click(System::Object^, System::EventArgs^)
{
    if (!runtimeReady || !game.trigger_dark()) return;
    refresh_game_ui();
    this->Invalidate();
}

System::Void Form1::Form1_MouseDown(System::Object^, MouseEventArgs^ e)
{
    if (!runtimeReady || viewScale<=0) return;
    // 畫面有置中邊距，先換回原本的 1120 x 780 座標。
    float x=(e->X-viewX)/viewScale;
    float y=(e->Y-viewY)/viewScale;
    bool left=e->Button==System::Windows::Forms::MouseButtons::Left;
    if (left && game.phase!=0 && !finishing() && x>=746 && x<1080 && y>=131 && y<159)
    {
        open_fusions((int)((x-746)/112));
        return;
    }
    if (!left && e->Button!=System::Windows::Forms::MouseButtons::Right) return;
    if (x<24 || x>=784 || y<224 || y>=680) return;
    if (!game.move_to((x-24)*GameSession::ArenaWidth/760.0f,
                      (y-224)*GameSession::ArenaHeight/456.0f)) return;
    refresh_game_ui();
    this->Invalidate();
}

System::Void Form1::Form1_Deactivate(System::Object^, System::EventArgs^)
{
    screenKeyHeld=false;
    burstKeyHeld = false;
    heldChoices=0;
}

int Form1::choice_slot(Keys key)
{
    if (key==Keys::D1 || key==Keys::NumPad1) return 0;
    if (key==Keys::D2 || key==Keys::NumPad2) return 1;
    if (key==Keys::D3 || key==Keys::NumPad3) return 2;
    return -1;
}

System::Void Form1::Form1_KeyUp(System::Object^, KeyEventArgs^ e)
{
    if(e->KeyCode==Keys::F11) screenKeyHeld=false;
    int slot=choice_slot(e->KeyCode);
    if (slot>=0) heldChoices &= ~(1<<slot);
    if (e->KeyCode == Keys::E) burstKeyHeld = false;

}

System::Void Form1::Form1_KeyDown(System::Object^ sender, KeyEventArgs^ e)
{
    if (!runtimeReady) return;
    if(e->KeyCode==Keys::F11 || (fullScreen && e->KeyCode==Keys::Escape)){
        e->Handled=true;
        if(e->KeyCode!=Keys::F11 || !screenKeyHeld) switch_screen(sender,EventArgs::Empty);
        if(e->KeyCode==Keys::F11) screenKeyHeld=true;
        return;
    }
    if (e->KeyCode == Keys::E)
    {
        // 每次按下只處理一次，不讓鍵盤自動重複清空黑球。
        e->Handled = true;
        if (!burstKeyHeld)
        {
            burstKeyHeld = true;
            burstButton_Click(sender, EventArgs::Empty);
        }

        return;
    }
    if(e->KeyCode==Keys::C)
    {
        e->SuppressKeyPress=true;
        open_cards(sender,EventArgs::Empty);
        return;
    }
    if (e->KeyCode == Keys::F2)
    {
        e->SuppressKeyPress = true;
        artButton_Click(sender, EventArgs::Empty);
        return;
    }
    if (e->KeyCode == Keys::R) { restartButton_Click(restartButton, EventArgs::Empty); e->SuppressKeyPress = true; }
    else if (e->KeyCode == Keys::Space)
    {
        if(finishing()) skip_finish();
        else if (game.phase == 0) pauseButton_Click(sender, EventArgs::Empty);
        e->SuppressKeyPress = true;
    }
    else if (game.phase==GameSession::DifficultyPhase || game.phase == 1 || game.phase == 4 || game.phase == 5 || game.phase == GameSession::EventPhase || game.phase==GameSession::EvolutionPhase)
    {
        int slot=choice_slot(e->KeyCode);
        if (slot<0) return;
        e->Handled=true;
        if (heldChoices & (1<<slot)) return;
        heldChoices |= 1<<slot;
        select_offer(slot);
    }
}

}
