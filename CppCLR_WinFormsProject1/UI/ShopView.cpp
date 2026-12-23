#include "../Form1.h"

namespace CppCLRWinFormsProject {

Button^ Form1::shop_control(int x,String^ label)
{
    Button^ b=gcnew Button();
    b->SetBounds(x,332,294,44);
    b->Text=label;
    b->Font=bodyFont;
    b->FlatStyle=System::Windows::Forms::FlatStyle::Flat;
    b->BackColor=Color::FromArgb(37,58,86);
    b->ForeColor=Color::White;
    b->Visible=false;
    b->Click+=gcnew EventHandler(this,&Form1::shop_control_click);
    b->Paint+=gcnew PaintEventHandler(this,&Form1::disabledButton_Paint);
    choicePanel->Controls->Add(b);
    return b;
}

void Form1::shop_control_click(Object^ sender,EventArgs^)
{
    if(game.phase!=4) return;
    if(sender!=extrasButton || game.shopPage!=0) return;
    game.shopPage=3;
    refresh_game_ui();
    this->Invalidate();
}

void Form1::extras_item(Button^ b,Label^ note,int slot)
{
    bool forge=game.shopPage==4;
    int id=game.shop.forgeCards[slot];
    String^ name=String::Empty;
    String^ info=String::Empty;
    if(forge)
    {
        name=id?card_name(id):L"沒有更多卡牌";
        if(id) info=String::Format(L"目前 {0} 層\r\n",game.cardCopies[id])+forge_effect(id);
    }
    else if(slot==0)
    {
        name=relic_name(game.shop.stockRelic)+L"  /  90 金";
        if(!game.shop.extraSold[slot] && game.shop.stockRelic>0)
            b->Image=relicIcons[game.shop.stockRelic];
        info=relic_info(game.shop.stockRelic);
        int sep=info->IndexOf(L"\r\n\r\n");
        if(sep>=0) info=info->Substring(0,sep);
    }
    else if(slot==1)
    {
        name=L"卡牌鍛造  /  45 金";
        info=L"選一張已持有的牌，強化被動一層。\r\n不觸發選牌推球。";
        if(game.shop.forgeCards[0]==0) info=L"目前沒有可強化的卡牌。";
    }
    else
    {
        name=L"第四球位  /  120 金";
        info=game.orb_capacity()==4?L"本局已擴充。":L"複製最左球到新位置。\r\n球位被動量與暗能上限 +50%。";
    }
    if(!forge && game.shop.extraSold[slot]) name=L"已售出";
    b->Text=String::Format(L"{0}    {1}",slot+1,name);
    b->Enabled=forge?(id>0 && game.card_eligible(id) && game.gold()>=45):game.extra_available(slot);
    b->BackColor=Color::FromArgb(53,61,91);
    note->Text=info;
    note->ForeColor=b->Enabled?cyan():muted();
    set_detail(b,info);set_detail(note,info);
}

void Form1::shop_item(Button^ button, Label^ label, int slot, String^ title, String^ info)
{
    bool available = game.can_buy(slot);
    String^ price = String::Format(L"{0} 金", game.shop.prices[slot]);
    if (game.shop.sold[slot]) price = L"已售出";
    else if (!available && slot == 0 && game.stage == 1 && game.health() >= game.current_max_hp()) price = L"生命已滿";
    else if (!available) price += L" · 金幣不足";
    button->Text = String::Format(L"{0}  {1}\r\n{2}", slot + 1, title, price);
    button->Enabled = available;
    button->BackColor = Color::FromArgb(35, 65, 87);
    label->ForeColor = available ? cyan() : muted();
    label->Text = info;
    set_detail(button, info);
    set_detail(label, info);
}

void Form1::element_item(Button^ button, Label^ label, int kind, int lv, String^ info)
{
    button->Enabled = true;
    button->BackColor = Color::FromArgb(35, 65, 87);
    button->Text = String::Format(L"{0}  {1}球  +1 級", kind, orb_name(kind));
    label->ForeColor = orb_color(kind);
    label->Text = String::Format(L"目前 Lv.{0}\r\n{1}", lv, info);
    set_detail(button, info);
    set_detail(label, info);
}

String^ Form1::forge_effect(int id)
{
    switch (id)
    {
    case 1: return L"電圈半徑再增加 30。";
    case 2: return L"多 1 次破甲備援，觸發時回復 8 點護甲。";
    case 3: return L"暗爆傷害 +4，每秒蓄能再 +2，上限再 +8。";
    case 4: return L"有護甲時，電圈傷害加成再提高 20 個百分點。";
    case 5: return L"持續傷害擊殺時再回復 8 點護甲。";
    case 6: return L"暗爆後，存活敵人再承受 6 點灼燒傷害。";
    case 9: return L"之後每次選牌多回復 6 點生命，溢出的一半轉為護甲。";
    case 11: return L"每 3 次普攻，額外雷傷再增加 9 點。";
    case 12: return L"現在和往後每波出場時，多獲得 6 點護甲。";
    case 13: return L"黑球達 1 級後，每 6 次普攻多獲得 1 次暗爆。";
    case 14: return L"普攻命中帶有持續傷害的敵人，再追加 4 點傷害。";
    case 15: return L"對精英與首領的普攻傷害加成再提高 35 個百分點。";
    case 16: return String::Format(L"暗爆增傷門檻從 {0:0}% 提高至 {1:0}%。",game.execute_threshold()*100.0f,
        Math::Min(100.0f,game.execute_threshold()*100.0f+20.0f));
    case 17: return L"每次擊殺再回復 4 點生命。";
    case 19: return L"霜電每級讓電圈基礎秒傷 +3。每張獨立疊加。";
    case 20: return L"護甲持續傷害基礎比例 +8 個百分點。再乘上冰球等級與寒蝕加成。";
    case 21: return L"雷蝕每級讓暗爆基礎傷害 +5。可再觸發低血量增傷。";
    case 22: return L"每 3 發有護甲吸收的攻擊，每張補回 4 護甲。";
    case 23: return L"每 5 次普攻追加 9 點元素傷害。目標已有持續傷害則改為 18 點。";
    case 24: return L"每啟用一種雙元素融合，每張使元素傷害 +4%，最多 +12%。";
    default: return String::Empty;
    }
}

void Form1::show_shop()
{
    stateLabel->Text = L"商店休整";
    bool finalShop = game.stage == 2;
    choiceTitle->Text = String::Format(finalShop ? L"第二關完成  ·  決戰商店       {0} 金" : L"第一關完成  ·  旅人商店       {0} 金", game.gold());
    choiceHelp->Font = screenFonts[layoutCount+0];
    choiceHelp->Text = String::Format(L"生命 {0:0}/{1:0}    護甲 {2:0}    ", (int)Math::Ceiling(game.health()), (int)Math::Ceiling(game.current_max_hp()), (int)Math::Ceiling(game.armor()));
    choiceHelp->Text += String::Format(L"電 Lv.{0}    冰 Lv.{1}    黑 Lv.{2}\r\n", game.lightningStacks, game.frostStacks, game.darkStacks);
    extrasButton->Visible=game.shopPage==0;
    if(game.shopPage>=3)
    {
        choiceTitle->Text=String::Format(L"進階商店    /    {0} 金",game.gold());
        choiceHelp->Text+=game.shopPage==4?L"選擇強化的卡牌，確認後扣 45 金。":L"點選遺物或球位立即購買。鍛造可先預覽。";
        extras_item(electricButton,electricDescription,0);
        extras_item(frostButton,frostDescription,1);
        extras_item(darkButton,darkDescription,2);
        choiceHintLabel->Text=L"每筆進階交易額外獲得 15 護甲、元素增傷 +10%，並觸發最左球一次，原球保留。";
        endRestartButton->Text=game.shopPage==4?L"返回進階商店":L"返回一般商店";
        return;
    }
    if (game.shopPage == 0)
    {
        if (game.journey.choice>=0) choiceHelp->Text+=event_receipt();
        else choiceHelp->Text += L"每件限購一次。藥水立即使用，其他商品可先查看再決定。";
        if (finalShop)
            shop_item(electricButton, electricDescription, 0, L"龍鱗藥劑", L"回復 35 生命。\r\n溢出的治療等量轉為護甲。\r\n滿血也能購買。");
        else shop_item(electricButton, electricDescription, 0, L"治療藥水", L"立即回復 35 生命。\r\n最多回到目前生命上限。");
        shop_item(frostButton, frostDescription, 1, L"元素強化", L"自選一種元素升 1 級。\r\n立即觸發效果，球位不變。\r\n每次購買元素傷害 +22%。");
        shop_item(darkButton, darkDescription, 2, L"卡牌三選一", L"從三張卡中選一張。\r\n立即推球並取得卡牌效果。\r\n返回商店會保留原選項。");
        endRestartButton->Text = finalShop ? L"第三關  ·  進入決戰" : L"前往第二關";
    }
    else
    {
        choiceHelp->Text += String::Format(L"選取下方一項即購買，花費 {0} 金。返回不扣款。", game.shop.prices[game.shopPage]);
        endRestartButton->Text = L"返回商店";
        if (game.shopPage == 1)
        {
            choiceHelp->Text += L"    購買後元素傷害再加 22 個百分點。";
            element_item(electricButton, electricDescription, 1, game.lightningStacks, L"電圈基礎傷害每秒 +8。");
            element_item(frostButton, frostDescription, 2, game.frostStacks, String::Format(L"獲得 {0:0} 護甲。\r\n有護甲時普攻附加持續傷害。", game.frost_gain()));
            element_item(darkButton, darkDescription, 3, game.darkStacks, L"增加 1 次待命暗爆。\r\n戰鬥時按 E 引爆。");
        }
        else
        {
            refresh_offer(electricButton, electricDescription, 0);
            refresh_offer(frostButton, frostDescription, 1);
            refresh_offer(darkButton, darkDescription, 2);
        }
    }
    if (finalShop)
    {
        arenaHelpLabel->Text = L"最後一次整備  /  商品已補貨，護甲、元素與球位全數保留。";
        choiceHintLabel->Text=L"本局首領    /    "+dragon_name(game.finalDragon)+L"    ·    "+dragon_trait(game.finalDragon);
    }
    else choiceHintLabel->Text = String::Format(L"第二關預告    {0}   →   {1}   →   {2}\r\n敵人生命為第一關的 4 倍、攻擊 +10。元素與融合等級跨關保留。", wave_preview(2,1), wave_preview(2,2), wave_preview(2,3));
}

}
