#include "../Form1.h"

namespace CppCLRWinFormsProject {

String^ Form1::evolution_name(int k,int branch)
{
    if(!branch) return String::Empty;
    if(k==1) return branch==1?L"天雷裁決":L"雷暴核心";
    if(k==2) return branch==1?L"絕對零度":L"永凍壁壘";
    return branch==1?L"深淵吞噬":L"暗影分裂";
}

String^ Form1::evolution_info(int k,int branch)
{
    if(k==1) return branch==1?L"每 3 次普攻追加一次單體落雷。\r\n傷害為電圈秒傷的 75%，精英或首領\r\n蓄力時提高至 150%。換目標保留進度。":L"電圈秒傷提高 35%。\r\n電圈半徑減少 30。";
    if(k==2) return branch==1?L"有護甲時，敵人的攻擊冷卻速度降低 25%。\r\n不影響技能蓄力或在途敵彈。":L"戰鬥中每 4 秒獲得 5 護甲。\r\n即使護甲耗盡仍會補充。";
    return branch==1?L"回復暗爆實際直接傷害的 12%。\r\n不計超出敵人生命的傷害。":L"暗爆命中後，存活目標再承受原傷害的 40%。\r\n不額外消耗黑球。";
}

void Form1::show_evolution()
{
    int k=game.evolving;
    stateLabel->Text=L"元素進化";
    choiceTitle->Text=orb_name(k)+L"球進化  ·  選擇分支";
    choiceHelp->Font=screenFonts[layoutCount+0];
    choiceHelp->Text=String::Format(L"目前 Lv.{0}    /    達到 5 級解鎖。每種元素每局限選一次，效果跨關保留。",game.stacks(k));
    electricButton->Text=L"1    "+evolution_name(k,1);
    frostButton->Text=L"2    "+evolution_name(k,2);
    electricButton->Enabled = true;
    frostButton->Enabled = true;
    electricButton->BackColor=Color::FromArgb(31,81,97);
    frostButton->BackColor=Color::FromArgb(76,57,103);
    electricDescription->Text=evolution_info(k,1);
    frostDescription->Text=evolution_info(k,2);
    electricDescription->ForeColor=cyan();
    frostDescription->ForeColor=purple();
    set_detail(electricButton,electricDescription->Text);
    set_detail(frostButton,frostDescription->Text);
    set_detail(electricDescription,electricDescription->Text);
    set_detail(frostDescription,frostDescription->Text);
    darkButton->Visible=false;
    darkDescription->Text=String::Format(L"目前等級\r\n電  {0}      冰  {1}      黑  {2}",game.lightningStacks,game.frostStacks,game.darkStacks);
    darkDescription->ForeColor=orb_color(k);
    set_detail(darkDescription,L"同時達標時，依電、冰、黑順序選擇。");
    choiceHintLabel->Text=L"進化不會消耗元素等級，也不會更動球位。按 1 或 2 確認，選完繼續原本的流程。";
}

// 卡牌顯示只讀核心資料。這些函式不抽牌，也不更動 offeredCards。
String^ Form1::card_name(int id)
{
    switch (id)
    {
    case 1: return L"雷霆拓域";
    case 2: return L"冰壁備援";
    case 3: return L"暗能蓄勢";
    case 4: return L"霜雷導體";
    case 5: return L"腐蝕寒流";
    case 6: return L"雷獄餘燼";
    case 7: return L"迴響核心〔唯一〕";
    case 8: return L"血祭契約";
    case 9: return L"生機循環";
    case 10: return L"三相共鳴〔唯一〕";
    case 11: return L"雷鳴三連";
    case 12: return L"冰川行軍";
    case 13: return L"暗潮循環";
    case 14: return L"凍傷追擊";
    case 15: return L"獵王印記";
    case 16: return L"暮色降臨";
    case 17: return L"汲魂之環";
    case 18: return L"稜鏡護盾〔唯一〕";
    case 19: return L"雷霜線圈";
    case 20: return L"冰脈侵蝕";
    case 21: return L"夜雷引信";
    case 22: return L"碎冰回填";
    case 23: return L"蝕刻齒輪";
    case 24: return L"三色光譜";
    default: return L"沒有可選卡牌";
    }
}

String^ Form1::orb_name(int kind)
{
    if (kind == 1) return L"電";
    if (kind == 2) return L"冰";
    if (kind == 3) return L"黑";
    return L"空";
}

String^ Form1::card_push_order(int id)
{
    String^ order = String::Empty;
    int count = GameSession::card_orb_count(id);
    for (int i = 0; i < count; ++i)
    {
        if (i > 0) order += L" → ";
        order += orb_name(GameSession::card_orb(id, i));
    }
    // 迴響核心從下張牌開始計算；只預覽，不在畫面更新中消耗機會。
    if (count > 0 && (game.echoChoicesRemaining > 0))
    {
        order += L" → ";
        order += orb_name(GameSession::card_orb(id, 0));
    }
    return order;
}

String^ Form1::card_description(int id)
{
    switch (id)
    {
    case 1:
        return L"每張使電圈半徑 +30。\r\n重複取得可持續擴大範圍。";
    case 2:
        return L"每張增加 1 次備援。\r\n護甲被打破後，若角色仍存活，\r\n補回 8 護甲並消耗 1 次備援。\r\n先結算本次傷害，再補盾。";
    case 3:
        return L"每張使暗爆傷害 +4。\r\n待命時每秒蓄能 +2，最多 8。\r\n下一次暗爆消耗蓄能。\r\n重複牌提高蓄能速度與上限。";
    case 4:
        return L"有護甲時，電圈傷害 +20%。\r\n每張效果相加。";
    case 5:
        return L"持續傷害擊殺敵人時，\r\n每張回復 8 護甲。";
    case 6:
        return L"暗爆後仍存活的敵人，\r\n在 2 秒內承受 6 點灼燒傷害。\r\n重複牌會疊加灼燒傷害。";
    case 7:
        return L"唯一牌。\r\n取得後的下兩次選牌，\r\n各追加該牌的第一顆球。\r\n共生效 2 次，不會永久觸發。";
    case 8:
        return L"生命上限 -10，最低 30。\r\n每張使元素傷害 +20%。\r\n不提高普通攻擊本體傷害。";
    case 9:
        return L"每次選牌，每張回復 6 生命。\r\n包含取得此牌的本次選擇。\r\n溢出的治療量有 50% 轉為護甲。";
    case 10:
        return L"唯一牌。\r\n電、冰、黑都達 2 級時，\r\n元素傷害提高 10%。\r\n融合等級維持兩者的較低等級。";
    case 11: return L"每 3 次普攻追加 9 點雷傷。\r\n重複取得提高追加傷害。";
    case 12: return L"立即獲得 6 護甲。\r\n往後每波出場再獲得 6 護甲。\r\n每張可疊加。";
    case 13: return L"黑球達 1 級後，每 6 次普攻\r\n每張增加 1 次待命暗爆。\r\n不增加黑球等級。";
    case 14: return L"普攻命中已有持續傷害的敵人，\r\n每張追加 4 點元素傷害。\r\n灼燒也能觸發。";
    case 15: return L"對精英和首領的普攻傷害 +35%。\r\n護甲附加的持續傷害也會提高。";
    case 16: return L"暗爆造成 150% 傷害的門檻\r\n每張提高 20 個百分點。\r\n從 35% 起，最高 100%。";
    case 17: return L"每擊敗一名敵人回復 4 生命。\r\n每張可疊加，不超過生命上限。";
    case 18: return L"每推出一顆舊球獲得 2 護甲。\r\n商店元素強化也會觸發。";
    case 19: return L"霜電每級讓電圈基礎秒傷 +3。\r\n每張獨立疊加。";
    case 20: return L"護甲持續傷害基礎比例 +8 個百分點。\r\n再乘上冰球等級與寒蝕加成。";
    case 21: return L"雷蝕每級讓暗爆基礎傷害 +5。\r\n可再觸發低血量增傷。";
    case 22: return L"每 3 發有護甲吸收的攻擊，\r\n每張補回 4 護甲。";
    case 23: return L"每 5 次普攻追加 9 點元素傷害。\r\n目標已有持續傷害則改為 18 點。";
    case 24: return L"每啟用一種雙元素融合，\r\n每張使元素傷害 +4%，最多 +12%。";
    default:
        return L"目前沒有可選卡牌。";
    }
}

void Form1::refresh_offer(System::Windows::Forms::Button^ button,
            System::Windows::Forms::Label^ description, int slot)
{
    int id = game.offeredCards[slot];
    if (id < 1 || id > GameSession::CardCount)
    {
        button->Text = L"沒有可選卡牌";
        button->Enabled = false;
        description->Text = String::Empty;
        set_detail(button, L"目前沒有有效的卡牌選項。");
        return;
    }
    button->Font = screenFonts[layoutCount+1];
    description->Font = screenFonts[layoutCount+0];
    button->Enabled = game.card_eligible(id);
    button->Text = String::Format(L"{0}  {1}\r\n推入：{2}", slot + 1, card_name(id), card_push_order(id));
    description->Text=card_description(id);
    if(game.phase==4) description->Font=screenFonts[layoutCount+2];
    int firstOrb = GameSession::card_orb(id, 0);
    if (firstOrb == 1) button->BackColor = Color::FromArgb(87, 70, 31);
    else if (firstOrb == 2) button->BackColor = Color::FromArgb(35, 65, 87);
    else button->BackColor = Color::FromArgb(65, 47, 92);
    description->ForeColor = orb_color(firstOrb);
    String^ details = String::Format(L"{0}\r\n推球順序：{1}\r\n本局已取得：{2} 張\r\n\r\n",
        card_name(id), card_push_order(id), game.cardCopies[id]);
    details += card_description(id);
    if (id == 3)
        details += L"\r\n例如兩張：暗爆 +8；每秒蓄能 +4，上限 16。\r\n蓄能整筆作用於下一次暗爆的全部目標，只消耗一次。";
    if (game.echoChoicesRemaining > 0)
        details += L"\r\n上方推球順序已包含本次迴響追加的第一球。";
    if (id == 10)
        details += L"\r\n霜電、雷蝕、寒蝕可並存；有對應兩種元素層數後才會啟用融合。";
    details += L"\r\n\r\n本次三張選項已固定；滑鼠移動或畫面更新不會重抽。";
    set_detail(button, details);
    set_detail(description, details);
}

String^ Form1::usage(int id)
{
    int n=game.cardCopies[id];
    switch(id)
    {
    case 1: return String::Format(L"半徑 +{0}",30*n);
    case 2: return String::Format(L"已用 {0}/{1}",game.guardUses,n);
    case 3: return String::Format(L"蓄能 {0:0}/{1}",game.darkCharge,8*n);
    case 4: return game.armor()>0 && game.lightningStacks ? L"增傷中" : L"等待護甲與電圈";
    case 7: return String::Format(L"已用 {0}/2",2-game.echoChoicesRemaining);
    case 8: return String::Format(L"元素 +{0}%",20*n);
    case 10:
        if(game.resonance_progress()==3) return L"元素傷害 +10%";
        return String::Format(L"達到 2 級  {0}/3",game.resonance_progress());
    case 11: return String::Format(L"普攻 {0}/3",game.pulseHits);
    case 13: return game.darkStacks?String::Format(L"普攻 {0}/6",game.darkHits):L"等待黑球升級";
    case 16: return String::Format(L"斬殺線 {0:0}%",game.execute_threshold()*100);
    case 19: return String::Format(L"電圈秒傷 +{0}",game.frost_lightning_level()*3*n);
    case 21: return String::Format(L"暗爆 +{0}",game.lightning_dark_level()*5*n);
    case 22: return String::Format(L"格擋 {0}/3",game.blocks);
    case 23: return String::Format(L"普攻 {0}/5",game.comboHits);
    case 24: return String::Format(L"元素 +{0}%",game.active_pairs()*4*n);
    default: return game.activations[id]?L"已觸發":L"等待觸發";
    }
}

Label^ Form1::book_label(Control^ owner,String^ text,int x,int y,int w,int h,Drawing::Font^ font,Color ink)
{
    Label^ label=gcnew Label();
    label->SetBounds(x,y,w,h);
    label->Font=font;
    label->TextAlign=ContentAlignment::MiddleLeft;
    label->Text=text;
    label->ForeColor=ink;
    owner->Controls->Add(label);
    return label;
}

void Form1::open_cards(Object^,EventArgs^)
{
    if(!runtimeReady) return;
    bool running=timer1->Enabled;
    timer1->Stop();
    Form^ view=gcnew Form();
    try
    {
        view->Text=L"Orb Rogue   /   我的卡牌";
        view->StartPosition=FormStartPosition::CenterParent;
        view->FormBorderStyle=System::Windows::Forms::FormBorderStyle::FixedDialog;
        view->MaximizeBox=false;
        view->MinimizeBox=false;
        view->ClientSize=Drawing::Size(880,552);
        view->BackColor=Color::FromArgb(12,23,37);
        book_label(view,String::Format(L"我的卡牌    /    共 {0} 張",acquired_card_count()),22,10,485,38,titleFont,Color::White);
        book_label(view,L"戰鬥與選擇已暫停。亮色為最近 2 秒觸發，灰色為本局次數已用完。",24,51,710,24,bodyFont,muted());
        Button^ closeBook=gcnew Button();
        closeBook->Text=L"返回  Esc";
        closeBook->DialogResult=System::Windows::Forms::DialogResult::Cancel;
        closeBook->SetBounds(733,20,123,38);
        closeBook->BackColor=Color::FromArgb(26,86,96);
        closeBook->ForeColor=Color::White;
        closeBook->FlatStyle=System::Windows::Forms::FlatStyle::Flat;
        view->Controls->Add(closeBook);
        view->CancelButton=closeBook;
        Panel^ list=gcnew Panel();
        list->SetBounds(16,88,850,450);
        list->AutoScroll=true;
        view->Controls->Add(list);
        int row=0;
        for(int pass=0;pass<3;pass++)
        for(int id=1;id<=GameSession::CardCount;id++)
        {
            int n=game.cardCopies[id];
            if(!n) continue;
            bool used=game.exhausted(id);
            bool recent=game.activations[id]>0 && game.elapsed-game.lastProc[id]<=2;
            if((used?2:recent?0:1)!=pass) continue;
            Panel^ tile=gcnew Panel();
            tile->SetBounds(4,row++*104,816,97);
            tile->BackColor=used?Color::FromArgb(31,38,48):recent?Color::FromArgb(21,63,76):Color::FromArgb(22,38,59);
            list->Controls->Add(tile);
            Color ink=used?Color::FromArgb(134,143,156):Color::White;
            Color accent=used?ink:orb_color(GameSession::card_orb(id,0));
            String^ title=card_name(id);
            if(id!=7 && id!=10 && id!=18) title+=String::Format(L" ×{0}",n);
            book_label(tile,title,14,5,224,34,headingFont,accent);
            book_label(tile,usage(id)+(used?L"  ·  耗盡":L""),15,45,220,31,bodyFont,ink);
            book_label(tile,card_description(id),242,2,361,92,bodyFont,ink);
            if(game.activations[id])
            {
                book_label(tile,String::Format(L"觸發 {0} 次",game.activations[id]),610,10,200,32,headingFont,used?ink:cyan());
                book_label(tile,String::Format(L"最近於 {0:0} 秒",game.lastProc[id]),610,48,200,28,bodyFont,ink);
            }
            else book_label(tile,(id==1||id==4||id==8||id==10||id==19||id==24)?L"持續被動":L"尚未觸發",610,22,200,44,bodyFont,muted());
        }
        if(!row) book_label(list,L"這局還沒有選牌。取得第一張後，就能在這裡查看效果。",18,24,750,45,headingFont,cyan());
        view->ShowDialog(this);
    }
    finally
    {
        delete view;
        heldChoices=0;
        burstKeyHeld=false;
        if(running && runtimeReady) timer1->Start();
    }
}

int Form1::acquired_card_count()
{
    int count = 0;
    for (int id = 1; id <= GameSession::CardCount; ++id) count += game.cardCopies[id];
    return count;
}

void Form1::show_build_details(Object^ sender, EventArgs^ e)
{
    if(runtimeReady) refresh_build_tooltips();
}

void Form1::refresh_build_tooltips()
{
    int count = acquired_card_count();
    statusTitleLabel->Text = String::Format(L"角色狀態 / 卡牌 {0} 張", count);
    String^ collection = String::Format(L"本局已取得 {0} 張卡牌：\r\n", count);
    for (int id = 1; id <= GameSession::CardCount; ++id)
        if (game.cardCopies[id] > 0)
            collection += String::Format(L"{0} × {1}\r\n", card_name(id), game.cardCopies[id]);
    collection += String::Format(L"\r\n備援剩餘 {0} 次 / 迴響剩餘 {1} 次選牌\r\n血祭契約 {2} 張",
        game.bonusShieldCharges, game.echoChoicesRemaining, game.cardCopies[8]);
    if (game.cardCopies[11]) collection += String::Format(L"\r\n雷鳴三連 {0}/3", game.pulseHits);
    if (game.cardCopies[13]) collection += String::Format(L"\r\n暗潮循環 {0}/6（需黑球等級）", game.darkHits);
    if (game.cardCopies[16]) collection += String::Format(L"\r\n暗爆增傷門檻 {0:0}%", game.execute_threshold() * 100.0f);
    if (game.cardCopies[22]) collection += String::Format(L"\r\n碎冰回填 {0}/3",game.blocks);
    if (game.cardCopies[23]) collection += String::Format(L"\r\n蝕刻齒輪 {0}/5",game.comboHits);
    if (game.cardCopies[24]) collection += String::Format(L"\r\n三色光譜 +{0}%",4*game.active_pairs()*game.cardCopies[24]);
    collection += String::Format(L"\r\n商店元素增傷 +{0}%",game.infusions*22+game.workshopBuff*10);
    collection+=L"\r\n每顆在位電球每 2 秒電擊 3 點，冰球每 3 秒回 1 甲。\r\n每顆黑球每秒累積 1 暗能，合計上限 12，下一發暗爆消耗。";
    for(int k=1;k<=3;k++) if(game.evolution[k])
        collection+=L"\r\n"+evolution_name(k,game.evolution[k])+L"  "+evolution_info(k,game.evolution[k]);
    set_detail(statusTitleLabel, collection);
    set_detail(hpLabel, String::Format(
        L"目前生命上限：{0:0}\r\n血祭契約：{1} 張\r\n元素傷害倍率：{2:0}%\r\n每張血祭降低 10 上限（最低 30），元素傷害 +20%。",
        game.current_max_hp(), game.cardCopies[8], game.elemental_damage_multiplier()*100));
    set_detail(armorLabel, String::Format(
        L"備援護甲剩餘：{0} 次\r\n目前護甲 DOT：普攻傷害的 {1:0}%\r\n護甲被打破後若仍存活，每次備援補回 8 護甲。\r\n先結算本次傷害，再補盾；無法挽救致死傷害。",
        game.bonusShieldCharges, game.effective_dot_ratio() * 100.0f)+String::Format(L"\r\n冰球每顆 +{0:0} 護甲。電圈持續命中時霜電每 5 秒 +{1:0}，回甲上限 {2:0}。",game.frost_gain(),game.frost_rate()*5,game.frost_limit()));
    set_detail(lightningLabel, String::Format(
        L"目前電圈半徑：{0:0}\r\n目前電圈 DPS：{1:0}\r\n雷霆拓域：{2} 張（每張半徑 +30）",
        game.effective_lightning_radius(), game.effective_lightning_dps(), game.cardCopies[1]));
    String^ darkDetails = String::Format(
        L"黑層數 {0} / 待命黑球 {1}\r\n目前暗爆傷害：{2:0}\r\n（含卡牌與蓄能；低血量加成另計）\r\n",
        game.darkStacks, game.pendingDark, game.effective_dark_damage());
    if (game.cardCopies[3] > 0)
        darkDetails += String::Format(L"暗能蓄能：{0:0} / {1}\r\n下一次暗爆的全部目標共用這筆蓄能，只消耗一次。",
            game.darkCharge, 8 * game.cardCopies[3]);
    else darkDetails += L"尚未取得暗能蓄勢，沒有額外蓄能。";
    set_detail(darkLabel, darkDetails);
    set_detail(fusionStrip,L"點一下查看融合數值，戰鬥會暫停。\r\n霜電回盾  /  雷蝕追加傷害  /  寒蝕強化持續傷害");

}

}
