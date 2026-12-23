#include "../Form1.h"

namespace CppCLRWinFormsProject {

void Form1::load_relic_icons()
{
    relicIcons=gcnew array<Image^>(GameSession::RelicCount+1);
    for(int i=1;i<=GameSession::RelicCount;++i)
    {
        Image^ source=load_one_image(String::Format(L"Relics/{0}.png",i));
        if(source==nullptr) continue;
        relicIcons[i]=gcnew Bitmap(source,48,48);
        delete source;
    }
    badges=gcnew array<Label^>(GameSession::RelicCapacity);
    for(int i=0;i<GameSession::RelicCapacity;++i)
    {
        Label^ badge=gcnew Label();
        badge->SetBounds(25+31*i,53,28,28);
        badge->Visible=false;
        this->Controls->Add(badge);
        badges[i]=badge;
    }
}

String^ Form1::relic_name(int id)
{
    switch(id)
    {
    case 1: return L"裂冰核";
    case 2: return L"餘燼瓶";
    case 3: return L"引雷針";
    case 4: return L"霜鐵齒輪";
    case 5: return L"雙生玉";
    case 6: return L"光譜鏡";
    case 7: return L"逆流石";
    case 8: return L"毒棘戒";
    case 9: return L"深淵契印";
    case 10: return L"聚雷晶";
    case 11: return L"永凍甲";
    case 12: return L"決鬥徽章";
    case 13: return L"護盾尖刺";
    case 14: return L"雙生扣環";
    case 15: return L"流影砂漏";
    case 16: return L"變色稜鏡";
    case 17: return L"流星爐心";
    case 18: return L"薄冰誓約";
    default: return L"空";
    }
}

String^ Form1::relic_info(int id)
{
    switch(id)
    {
    case 1: return L"每波首次被敵彈打破護甲，\r\n存活時增加 1 次待命暗爆。\r\n不需要黑球，也不增加黑球等級。";
    case 2: return L"暗爆後，存活目標受到灼燒。\r\n2 秒共 12 點，已有持續傷害時\r\n改為 24 點。";
    case 3: return L"目標已有持續傷害時，\r\n電圈及天雷裁決對它的傷害 +35%。";
    case 4: return L"每 4 次普攻獲得 2 護甲。\r\n可抵擋隨後抵達的敵彈。";
    case 5: return L"連續推出同色球時，\r\n從第二顆起每顆回復 4 生命。\r\n商店元素強化也計入。";
    case 6: return L"球位中同時有電、冰、黑時，\r\n所有元素傷害提高 20%。\r\n球位改變後即時重新判斷。";
    case 7: return L"損失生命全額、護甲吸收量的一半\r\n加到下次普攻，最多 12 點。";
    case 8: return L"每次普攻施毒，3 秒共 4 點。\r\n已有持續傷害時改為 6 點。\r\n每層獨立計時，可疊加。";
    case 9: return L"暗爆直接傷害 ×2，含蓄能。\r\n代價　基礎生命上限 -30%。\r\n其他上限扣減另計。";
    case 10: return L"電圈傷害 +65%。\r\n代價　電圈半徑 -35。";
    case 11: return L"冰球額外給 6 護甲，\r\n霜電回甲上限只計前三層。\r\n代價　護甲持續傷害 -35%。";
    case 12: return L"普攻傷害 +50%。\r\n代價　敵人攻擊基礎傷害 +2。";
    case 13: return L"有護甲時普攻追加 3 點元素傷害。";
    case 14: return L"連續推出同色舊球時，\r\n從第二顆起每顆 +4 護甲。";
    case 15: return L"每關首次躲開精英技能，暗爆 +1。\r\n每次躲開首領主技能，\r\n暗爆 +1、護甲 +6。";
    case 16: return L"推出的舊球與前一顆不同色時，\r\n元素傷害永久 +3%，最多 6 層。";
    case 17: return L"元素傷害 +30%。\r\n代價　普攻主傷害 −20%。";
    case 18: return L"普攻主傷害 +35%。\r\n代價　冰球給甲及霜電回甲上限 −35%。";
    default: return String::Empty;
    }
}

String^ Form1::tier_name(int id)
{
    if (GameSession::relic_tier(id)==2) return L"傳說 · 有代價";
    if (GameSession::relic_tier(id)==1) return L"稀有";
    return L"普通";
}

void Form1::relic_button(Button^ button, Label^ description, int slot)
{
    int id = game.relicOffers[slot];
    button->Image=relicIcons[id];
    button->Enabled = true;
    int tier = GameSession::relic_tier(id);
    button->Text = String::Format(L"{0}   {1}\r\n{2}", slot + 1, relic_name(id), tier_name(id));
    button->BackColor = Color::FromArgb(32,70,86);
    description->ForeColor = cyan();
    if (tier==1)
    {
        button->BackColor = Color::FromArgb(68,48,96);
        description->ForeColor = purple();
    }
    if (tier==2)
    {
        button->BackColor = Color::FromArgb(106,64,22);
        description->ForeColor = electric();
    }
    description->Text = relic_info(id);
    set_detail(button, description->Text);
    set_detail(description, description->Text);
}

void Form1::refresh_relics()
{
    for (int i=0;i<badges->Length;++i)
    {
        Label^ badge=badges[i];
        if(i>=game.relicCount) {badge->Visible=false;continue;}
        int id=game.relics[i];
        if(badge->Name!=relic_name(id) || (badge->Image!=nullptr && badge->Image->Width!=px(28)))
        {
            Image^ old=badge->Image;
            badge->Image=nullptr;
            if(old!=nullptr) delete old;
            if(relicIcons[id]!=nullptr) badge->Image=gcnew Bitmap(relicIcons[id],px(28),px(28));
            badge->Name=relic_name(id);
        }
        String^ summary=relic_name(id);
        if (id == 1 && game.breakUsed) summary += L"（已用）";
        if (id == 4) summary += String::Format(L" {0}/4", game.relicHits[id]);
        if (id == 15 && game.relicHits[15]>0) summary += L"（本關精英獎勵已領）";
        if (id == 6 && game.rainbow_active()) summary += L"（生效）";
        if (id == 16) summary += String::Format(L" {0}/6",game.chain);
        if (id == 7) summary += String::Format(L" +{0:0}", game.storedPain);
        set_detail(badge,summary+L"  "+tier_name(id)+L"\r\n"+relic_info(id));
        badge->Visible=badge->Image!=nullptr;
    }
}

}
