#include "../Form1.h"

namespace CppCLRWinFormsProject {

String^ Form1::kind_name(int kind)
{
    if (kind == 0) return L"遊蕩者";
    if (kind == 1) return L"迅爪";
    if (kind == 2) return L"鐵殼";
    if (kind == 3) return L"核心看守";
    if (kind == 4) return L"疾風蝠";
    if (kind == 5) return L"石芽";
    if (kind == 6) return L"雷刺";
    if (kind == 7) return L"熔蠶";
    if (kind == 8) return L"追影狼王";
    if (kind == 9) return L"岩冠巨像";
    if (kind == GameSession::BossKind) return dragon_name(game.dragon);
    return L"敵人";
}

String^ Form1::dragon_name(int id)
{
    if (id == 1) return L"霜鏡白龍";
    if (id == 2) return L"蝕月影龍";
    return L"燼冠紅龍";
}

String^ Form1::dragon_trait(int id)
{
    if(id==1) return L"冰晶會折返，第三階段分兩圈射出。冰環蓄力時貼近或遠離。";
    if(id==2) return L"影門橫縱交射，第三階段追加錯位彈幕。每三輪斜走躲十字。";
    return L"火扇連掃三次，剩 25% 血時追加回掃。龍息逐階擴大。";
}

String^ Form1::enemy_name(int index)
{
    return kind_name(game.enemy_kind(index));
}

String^ Form1::skill_text(int kind)
{
    switch (kind)
    {
    case 0: return L"三發掃射，殘影期間普攻減傷 50%";
    case 1: return String::Format(L"雙扇間隔 {0:0} 毫秒，近身第二輪 +{1:0}",450.0f*game.shot_interval_scale(),2*game.shot_damage_scale());
    case 2: return L"三層甲，普攻減傷 40%，同伴減傷 20%";
    case 3: return L"交錯環射 · 每圈換空隙，震波時退出紅圈";
    case 4: return L"每兩輪回血 4，同伴陣亡時加速出手";
    case 5: return L"半血回復 10%，同伴回血 12，環射加速";
    case 6: return String::Format(L"第三輪 +{0:0}，進入電圈可消除加傷",3*game.shot_damage_scale());
    case 7: return L"半血七發，離開腳下火圈";
    case 8: return L"影牙夾擊 · 側移避開交會點與突進路線";
    case 9: return String::Format(L"裂岩 · 每顆分裂三發，每第三輪 +{0:0}，避開落石圈",5*game.shot_damage_scale());
    default: return L"半血強化";
    }
}

String^ Form1::active_skill(int index)
{
    int kind = game.enemy_kind(index);
    if(game.enemies[index].traitFlash>0){
        if(kind==1) return String::Format(L"近襲 +{0:0}",2*game.shot_damage_scale());
        if(kind==6) return L"已導地";
        if(kind==4 && game.partner(index)<0) return L"急襲";
        return L"萌生回血";
    }
    if(kind==1 && game.enemies[index].shotsFired%2==1)
        {
        if(game.enemy_distance(index)<=GameSession::ClawRange) return String::Format(L"近襲 +{0:0}",2*game.shot_damage_scale());
        return L"連襲";
    }
    if(game.guarded(index)) return L"護衛 −20%";
    if (kind == 3 && game.enemies[index].shellBlocks>0) return L"格擋待命";
    if (kind == 9 && game.enemies[index].shotsFired%3 == 2) return L"下輪重擊";
    if (kind == 8 && game.enemies[index].shotsFired%2 == 1) return L"下輪追射";
    if (game.enemies[index].skillFlash > 0)
    {
        if (kind==3) return L"格擋";
        if (kind==8) return L"追牙";
        if (kind==9) return String::Format(L"碎岩 +{0:0}",5*game.shot_damage_scale());
        switch (kind)
        {
        case 0: return L"迷蹤 −50%";
        case 1: return L"連襲";
        case 2: return L"硬甲 −40%";
        case 4: return L"汲血";
        case 5: return L"萌生 +10%";
        case 6: return String::Format(L"蓄雷 +{0:0}",3*game.shot_damage_scale());
        case 7: return String::Format(L"裂殼 −{0:0}",2*game.shot_damage_scale());
        }
    }
    if (kind == 2 && game.enemies[index].shellBlocks < 3)
        return String::Format(L"甲 ×{0}", 3 - game.enemies[index].shellBlocks);
    if (kind == 6 && game.enemies[index].shotsFired % 3 == 2) return game.enemy_distance(index)<=GameSession::GroundRange?L"導地中":L"蓄雷中";
    if (kind == 7 && game.enemies[index].point.HP <= game.enemy_max_hp(index) * 0.5f) return L"裂殼";
    return L"";
}

String^ Form1::wave_preview(int stage, int wave)
{
    if (stage == GameSession::FinalStage) return kind_name(GameSession::BossKind);
    if (stage < 1 || stage > 2 || wave < 1 || wave > GameSession::WaveCount) return L"";
    int first = (wave - 1) * 2;
    String^ names = kind_name(game.roster[stage - 1][first]);
    if (wave < 3)
        return String::Format(L"{0} ＋ {1}", names, kind_name(game.roster[stage - 1][first+1]));
    return String::Format(L"精英 {0}", names);
}

Color Form1::enemy_color(int index)
{
    if (game.enemy_enraged(index)) return Color::FromArgb(255, 105, 91);
    int kind = game.enemy_kind(index);
    if (kind == 1) return Color::FromArgb(255, 178, 92);
    if (kind == 2) return Color::FromArgb(143, 181, 208);
    if (kind == 3) return Color::FromArgb(193, 149, 255);
    if (kind == 4) return Color::FromArgb(121,219,245);
    if (kind == 5) return Color::FromArgb(170,213,126);
    if (kind == 6) return Color::FromArgb(255,222,95);
    if (kind == 7) return Color::FromArgb(255,130,76);
    if (kind == 8) return Color::FromArgb(111,172,255);
    if (kind == 9) return Color::FromArgb(225,194,142);
    return Color::FromArgb(237, 121, 143);
}

String^ Form1::elite_forecast(int index)
{
    int k=game.enemy_kind(index);
    float scale=game.shot_damage_scale();
    float ms=1000.0f*game.shot_interval_scale();
    String^ text=String::Format(enemy_name(index) + L" ≤{0:0}%：傷害 {1:0}→{2:0}",
        game.eliteEnrageThreshold*100.0f,(game.types[k].damage+game.shot_bonus())*scale,
        (game.types[k].rageDamage+game.shot_bonus())*scale);
    float normal=game.types[k].interval;
    float rage=game.types[k].rageInterval;
    return text+String::Format(L" / 間隔 {0:0}→{1:0} 毫秒",normal*ms,rage*ms)
        +String::Format(L" / 開場限傷 {0} 秒",game.elite_guard_duration());
}

String^ Form1::escape_tip()
{
    if(game.dragon==0) return L"側移離開扇形";
    if(game.dragon==1) return L"貼近白龍或遠離冰環";
    return L"斜走離開十字";
}

String^ Form1::boss_prompt()
{
    if(!game.enemies[0].enable) return L"首領倒下，等待在途攻擊結算";
    if(game.breathLeft>0)
    {
        String^ status=L"技能落下倒數";
        String^ foot=game.danger_here()?escape_tip():L"已在安全區";
        return String::Format(status+L"   /   {0:0} 毫秒   /   "+foot,1000.0f*(game.breathLeft));
    }
    if(game.breathFlash>0)
    {

        if(game.avoided) return L"成功閃避！  /  技能落空";
        if(game.dragon==1) return L"白龍完成修復";
        return game.dragon==2?L"影印爆發  ·  十字斬":L"龍息爆發";
    }

    if(game.dragon_phase()==3 && game.dragon==1)
        return String::Format(L"雙環冰晶 {0}/3  /  第二圈穿過空隙，留意折返",game.enemies[0].shotsFired%3);
    if(game.dragon_phase()==3 && game.dragon==2)
        return String::Format(L"影印 {0}/3  /  第三排錯開半格，移出原本空隙",game.marks);
    if(game.dragon==2) return String::Format(L"影門交叉射擊  /  影印 {0}/3  /  斜走躲十字",game.marks);
    if(game.dragon==1) return String::Format(L"折返冰晶 {0}/3  /  留意回程，冰環內外皆可躲避",game.enemies[0].shotsFired%3);
    if(game.dragon_phase()==3) return String::Format(L"四連火扇  /  注意回掃  /  龍息 {0:0} 秒後蓄力",(int)Math::Ceiling(game.breathWait));
    return String::Format(L"三連火扇  /  穿過空隙  /  龍息 {0:0} 秒後蓄力",(int)Math::Ceiling(game.breathWait));

}

void Form1::show_enemy_details(Object^ sender, EventArgs^ e)
{
    if(runtimeReady) refresh_encounter_details();
}

void Form1::refresh_encounter_details()
{
    if(game.boss_stage()){
        String^ rule=dragon_name(game.dragon)+L" · "+dragon_trait(game.dragon);
        set_detail(stageLabel,rule);
        set_detail(arenaHelpLabel,rule);
        return;
    }
    String^ detail = String::Format(stage_name() + L"：2 + 2 + 1，合計 {0} 波。\r\n目前第 {1} 波，存活 {2} 名敵人。\r\n",
        GameSession::WaveCount, game.wave_number(), game.wave_alive_count());
    detail += L"換波不補血、不重設卡牌與球位；既有敵彈持續結算。\r\n\r\n";
    for (int i = 0; i < GameSession::EnemyCount; ++i)
    {
        if (!game.enemy_spawned(i) || !game.enemies[i].enable) continue;
        detail += String::Format(L"{0}（{1} 金）", enemy_name(i), game.drops[i]);
        detail += L" " + skill_text(game.enemy_kind(i));
        detail += String::Format(L"：HP {0:0} / 速度 {1:0} / 傷害 {2:0}",
            game.enemy_max_hp(i), game.enemy_speed(i), game.enemy_shot_damage(i));
        detail += String::Format(L" / 冷卻 {0:0} 毫秒\r\n", 1000.0f*game.cadence(i));
        if (game.is_elite(i))
        {
            detail += elite_forecast(i);
            detail += L"\r\n";
        }
    }
    set_detail(stageLabel, detail);
    set_detail(arenaHelpLabel, detail);
}

void Form1::refresh_encounter_ui()
{
    arenaHelpLabel->ForeColor = muted();
    if (game.boss_stage())
    {
        arenaHelpLabel->ForeColor=Color::FromArgb(255,184,115);
        arenaHelpLabel->Text=boss_prompt();
        if(game.followLeft>0){
            String^ warning=game.dragon==0?L"餘燼  ·  離開燃燒區":game.dragon==1?L"冰爆  ·  退出內圈":L"影襲  ·  離開 X 形區域";
            arenaHelpLabel->Text=String::Format(warning+L"    {0:0} 毫秒",1000.0f*(game.followLeft));
            arenaHelpLabel->ForeColor=game.follow_danger()?Color::Salmon:cyan();
            return;
        }
        if(game.breathLeft>0) arenaHelpLabel->ForeColor=game.danger_here()?Color::Salmon:cyan();
        if(game.armor()<=0 && !(game.hard && game.breathLeft>0)) arenaHelpLabel->Text+=L"   /   破甲反攻 +35% 元素";
        return;
    }
    arenaHelpLabel->Text = String::Format(
        L"本波存活 {0}/{1} / 側移躲開彈頭。",
        game.wave_alive_count(), game.wave_enemy_count());
    String^ reminders = L"";
    for (int i = 0; i < GameSession::EnemyCount; ++i)
    {
        if (!game.enemy_spawned(i) || !game.enemies[i].enable) continue;
        if (!game.is_elite(i))
        {
            if (reminders->Length) reminders += L"     /     ";
            reminders += enemy_name(i) + L"  " + skill_text(game.enemy_kind(i));
            continue;
        }
        arenaHelpLabel->Text = enemy_name(i) + (game.enemy_enraged(i) ? L"〔強化〕  " : L"  ") + skill_text(game.enemy_kind(i));
    }
    if (reminders->Length) arenaHelpLabel->Text = reminders;
    for(int i=0;i<4;i++) if(game.enemies[i].emberWait>0){
        arenaHelpLabel->ForeColor=Color::Salmon;
        arenaHelpLabel->Text=String::Format(L"裂殼爆破  /  離開火圈或擊敗熔蠶  /  {0:0} 毫秒",1000*game.enemies[i].emberWait);
    }
    if(game.zoneKind!=0 && game.zoneLeft>0){
        String^ tip=game.zoneKind==8?L"獵影突進  ·  往側面移動":game.zoneKind==9?L"隕石重擊  ·  離開落石圈":L"護核震波  ·  遠離看守";
        arenaHelpLabel->Text=String::Format(tip+L"    /    {0:0} 毫秒",1000.0f*(game.zoneLeft));
        arenaHelpLabel->ForeColor=Color::FromArgb(255,150,109);
    } else if(game.zoneKind!=0 && game.zoneFlash>0){
        arenaHelpLabel->Text=game.zoneHit?L"精英技能命中。":L"成功避開精英技能！";
        arenaHelpLabel->ForeColor=game.zoneHit?Color::Salmon:cyan();
    }
    if(game.elite_guard_seconds()>0)
        arenaHelpLabel->Text+=String::Format(L"    /    精英限傷 {0} 秒",game.elite_guard_seconds());
}

}
