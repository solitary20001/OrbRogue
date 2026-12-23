#include "../Form1.h"

namespace CppCLRWinFormsProject {

String^ Form1::event_name(int kind)
{
    switch (kind)
    {
    case GameSession::Altar: return L"神秘祭壇";
    case GameSession::Core: return L"故障核心";
    case GameSession::Merchant: return L"流浪商人";
    case GameSession::Chest: return L"古代寶箱";
    case GameSession::Workshop: return L"破損的機械工坊";
    case 6: return L"霜種苗圃";
    case 7: return L"斷橋求救";
    case 8: return L"廢棄發電站";
    case 9: return L"月影泉";
    case 10: return L"結晶花園";
    case 11: return L"旅人歸來";
    default: return String::Empty;
    }
}

String^ Form1::event_relic_effect()
{
    String^ text=relic_info(game.journey.relic);
    int end=text->IndexOf(L"\r\n\r\n");
    if (end>=0) text=text->Substring(0,end);
    text=text->Replace(L"\r\n",L"");
    if (game.journey.relic==9)
        text=String::Format(L"暗爆直接傷害翻倍。代價為生命上限從 {0:0} 降至 {1:0}，超出的生命會被扣除。",game.current_max_hp(),game.pact_max_hp());
    if (game.journey.relic==12) text=L"普攻傷害提高 50%，代價為敵人的攻擊基礎傷害都增加 2 點。";
    return text;
}

void Form1::event_option(int i, String^ label, String^ note, String^ hint)
{
    EventOption^ option=eventPanel->options[i];
    bool allowed=game.can_choose_event(i);
    option->present(label,note,i==2 ? muted() : eventPanel->accent,allowed);
    set_detail(option,String::IsNullOrEmpty(hint) ? note : hint);
}

String^ Form1::payment_info(int cost, bool life)
{
    if (life)
    {
        if (game.health()<=cost) return String::Format(L"生命不足，支付後必須存活。需要超過 {0} 點生命。",cost);
        return String::Format(L"支付 {0} 點生命，護甲不變。",cost);
    }
    if (game.gold()<cost) return String::Format(L"金幣不足，還差 {0} 金。",cost-game.gold());
    return String::Format(L"支付 {0} 金，保留目前生命。",cost);
}

void Form1::show_event()
{
    EventPanel^ panel=eventPanel;
    panel->kind=game.journey.kind;
    panel->rewardIcon=nullptr;
    if(panel->kind==GameSession::Altar || panel->kind==GameSession::Chest)
        panel->rewardIcon=relicIcons[game.journey.relic];
    panel->eventName=event_name(game.journey.kind);
    panel->stageText=stage_name()+L"    /    旅途事件";
    panel->stats=String::Format(L"生命  {0:0} / {1:0}       護甲  {2:0}",game.health(),game.current_max_hp(),game.armor())
        + String::Format(L"       金幣  {0}             下一站    {1}",game.gold(),game.stage==1 ? L"旅人商店" : L"決戰商店");
    String^ relic=relic_name(game.journey.relic);
    switch (game.journey.kind)
    {
    case GameSession::Seed:
        panel->accent=frost();
        panel->story1=L"一顆冰晶埋在凍土裡。";
        panel->story2=L"它還缺一點熱量。";
        panel->subject=L"跨關委託  /  冰晶";
        panel->explanation=L"種下冰晶，下一關結束必定造訪結晶花園。";
        event_option(0,L"埋下冰晶    −15 金",L"下次可選雙冰，或電、黑各一。",nullptr);
        event_option(1,L"拆下外殼",L"立即獲得 12 護甲，不開啟後續事件。",nullptr);
        break;
    case GameSession::Rescue:
        panel->accent=electric();
        panel->story1=L"橋下傳來呼救聲。";
        panel->story2=L"繩索已經磨斷了一半。";
        panel->subject=L"跨關委託  /  旅人";
        panel->explanation=L"救下旅人，下一關結束時他會帶著補給回來。";
        event_option(0,L"拉起旅人    −10 生命",L"下次可選旅費或暗爆補給。",nullptr);
        event_option(1,L"收集橋上的零件",L"獲得 12 金，不開啟後續事件。",nullptr);
        break;
    case GameSession::Dynamo:
        panel->accent=electric();
        panel->story1=L"渦輪還在轉動。";
        panel->story2=L"最後一格電量仍亮著。";
        panel->subject=L"電力分配";
        panel->explanation=L"直接強化不會移動球位。";
        event_option(0,L"重啟線圈    −20 金",L"觸發一次電球推出效果，電球等級 +1。",nullptr);
        event_option(1,L"回收護板",L"立即獲得 10 護甲。",nullptr);
        break;
    case GameSession::Moonwell:
        panel->accent=purple();
        panel->story1=L"泉水映出兩個月亮。";
        panel->story2=L"水面開始結霜。";
        panel->subject=L"選擇泉水的用途";
        panel->explanation=L"喝下泉水恢復生命，或把月影封進黑球。";
        event_option(0,L"飲下泉水",L"回復 20 生命，不超過上限。",nullptr);
        event_option(1,L"封存月影",L"待命暗爆 +1，護甲 +5，黑球等級不變。",nullptr);
        break;
    case GameSession::Garden:
        panel->accent=frost();
        panel->story1=L"那顆冰晶長成了樹。";
        panel->story2=L"枝頭掛滿不同顏色的果實。";
        panel->subject=L"霜種苗圃  /  收成";
        panel->explanation=L"你在第一關種下的冰晶成熟了。直接觸發兩次元素效果，球位不變。";
        event_option(0,L"採下雙霜果",L"連續觸發兩次冰球效果，獲得護甲。",nullptr);
        event_option(1,L"採下夜雷果",L"依序觸發電球和黑球，各升 1 級。",nullptr);
        break;
    case GameSession::Reunion:
        panel->accent=electric();
        panel->story1=L"熟悉的繩結掛在門邊。";
        panel->story2=L"旅人留下了兩只背包。";
        panel->subject=L"斷橋求救  /  謝禮";
        panel->explanation=L"旅人認出了你。他要把一份物資送給救命恩人。";
        event_option(0,L"收下旅費",L"獲得 35 金及 12 護甲。",nullptr);
        event_option(1,L"取走戰鬥補給",L"備援 +1 次，待命暗爆 +2。",nullptr);
        break;
    case GameSession::Altar:
        panel->accent=Color::FromArgb(202,164,255);
        panel->story1=L"水晶映出一件遺物。";
        panel->story2=L"石座上有兩道凹槽。";
        panel->subject=L"稀有遺物    ·    "+relic;
        panel->explanation=event_relic_effect()+L"\r\n選一種代價即可帶走遺物，原有的遺物全部保留。";
        event_option(0,L"獻出 15 點生命",payment_info(15,true),relic_info(game.journey.relic));
        event_option(1,L"投入 35 金",payment_info(35,false),relic_info(game.journey.relic));
        break;
    case GameSession::Core:
    {
        panel->accent=Color::FromArgb(255,160,108);
        panel->story1=L"核心的外殼裂了。";
        panel->story2=L"三條導線仍在閃爍。";
        panel->subject=L"重新分配元素    ·    "+orb_name(game.journey.element)+L"球等級 −1";
        panel->explanation=L"其餘兩種元素各升 1 級，融合等級隨之更新。\r\n只調整層數，保留球位、護甲和待爆黑球，不會觸發推球效果。";
        String^ change=String::Format(L"目前    電 Lv.{0}    冰 Lv.{1}    黑 Lv.{2}",game.lightningStacks,game.frostStacks,game.darkStacks);
        event_option(0,L"接回導線",change,nullptr);
        event_option(1,L"拆解零件    +10 金",L"所有元素維持原等級。",nullptr);
        break;
    }
    case GameSession::Merchant:
    {
        panel->accent=Color::FromArgb(106,228,202);
        panel->story1=L"商人攤開兩張牌。";
        panel->story2=L"「只賣一張，你挑吧。」";
        panel->subject=L"路邊特賣    ·    選一張立即入手";
        panel->explanation=L"購買會推球並觸發選牌效果，不占用下一間商店的購買次數。\r\n移到選項上查看完整效果。支付生命會直接扣血。";
        for(int i=0;i<2;i++){
            int id=game.journey.cards[i];
            String^ price=i==0?L"40 金":L"18 生命";
            String^ title=price+L"    /    "+card_name(id)+L"    ·    "+card_push_order(id);
            String^ note=card_description(id)->Replace(L"\r\n",L" ");
            if(!game.can_choose_event(i)) note=payment_info(i==0?40:18,i==1);
            event_option(i,title,note,card_description(id));
        }
        break;
    }
    case GameSession::Chest:
        panel->accent=Color::FromArgb(255,204,109);
        panel->story1=L"箱蓋下露出一袋金幣。";
        panel->story2=L"另一層鎖後藏著什麼？";
        panel->subject=L"傳說遺物    ·    "+relic;
        panel->explanation=event_relic_effect()+L"\r\n可以安全拿走金幣，也可以放棄金幣，嘗試打開內層。";
        event_option(0,L"拿走錢袋    +20 金",L"不會觸動機關。",nullptr);
        event_option(1,L"打開內層    ·    成功率 50%",game.health()<=12 ? L"生命不足，嘗試開鎖需要超過 12 點生命。"
            : L"成功獲得「"+relic+L"」，失敗扣除 12 點生命。",relic_info(game.journey.relic));
        break;
    case GameSession::Workshop:
        panel->accent=Color::FromArgb(122,204,255);
        panel->story1=L"熔爐快要熄滅了。";
        panel->story2=L"餘溫只夠再敲一次。";
        panel->subject=L"強化一張已有的卡牌    ·    20 金";
        panel->explanation=L"選一張卡牌，讓它的被動效果再疊加一層。球位和迴響次數不變。\r\n"+payment_info(20,false);
        for (int i=0;i<2;++i)
        {
            int id=game.journey.cards[i];
            if (!id) { event_option(i,L"沒有第二張可強化的牌",L"本次只有一張牌符合條件。",nullptr); continue; }
            int copies=game.cardCopies[id];
            event_option(i,String::Format(L"{0}    ·    目前 {1} 層",card_name(id),copies),
                forge_effect(id),card_description(id));
        }
        break;
    }
    event_option(2,L"略過，前往商店",game.journey.kind==GameSession::Merchant ?
        L"不買特賣卡，保留生命與金幣。" : L"不花費生命或金幣，也不領取獎勵。",nullptr);
    panel->Visible=true;
    panel->BringToFront();
    panel->Invalidate();
}

String^ Form1::event_receipt()
{
    String^ name=event_name(game.journey.kind)+L"    ·    ";
    int slot=game.journey.choice;
    if (slot==2) return name+L"已略過，沒有花費。";
    switch (game.journey.kind)
    {
    case GameSession::Seed: return name+(slot==0 ? L"已種下冰晶，下關必到結晶花園。" : L"獲得 12 護甲。");
    case GameSession::Rescue: return name+(slot==0 ? L"旅人將在下關帶回補給。" : L"獲得 12 金。");
    case GameSession::Dynamo: return name+(slot==0 ? L"電球等級 +1。" : L"獲得 10 護甲。");
    case GameSession::Moonwell: return name+(slot==0 ? L"飲下泉水，最多回復 20 生命。" : L"待命暗爆 +1，護甲 +5。");
    case GameSession::Garden: return name+(slot==0 ? L"已觸發雙冰。" : L"已觸發電球及黑球。");
    case GameSession::Reunion: return name+(slot==0 ? L"獲得 35 金及 12 護甲。" : L"備援 +1 次，待命暗爆 +2。");
    case GameSession::Altar: return name+(slot==0 ? L"支付 15 點生命，獲得「" : L"支付 35 金，獲得「")+relic_name(game.journey.relic)+L"」。";
    case GameSession::Core: return name+(slot==1 ? L"拆解獲得 10 金。" : orb_name(game.journey.element)+L"球等級 −1，其餘兩種元素各 +1。");
    case GameSession::Merchant: return name+(slot==0 ? L"支付 40 金，取得「" : L"支付 18 生命，取得「")+card_name(game.journey.cards[slot])+L"」。";
    case GameSession::Chest:
        if (slot==0) return name+L"獲得 20 金。";
        if (!game.journey.chestWon) return name+L"觸動機關，失去 12 點生命。";
        return name+L"成功開鎖，獲得「"+relic_name(game.journey.relic)+L"」。";
    case GameSession::Workshop: return name+L"支付 20 金，已強化「"+card_name(game.journey.cards[slot])+L"」。";
    default: return String::Empty;
    }
}

}
