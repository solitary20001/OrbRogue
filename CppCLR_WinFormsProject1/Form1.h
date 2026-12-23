#pragma once
#include "GameSession.h"
#include "ArtGallery.h"
#include "EventPanel.h"

// 全程共用一份遊戲狀態，定義在 Form1.cpp。
extern GameSession game;

namespace CppCLRWinFormsProject {
    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Drawing;
    using namespace System::Drawing::Drawing2D;
    using namespace System::IO;
    using namespace System::Windows::Forms;

    public ref class Form1 : public System::Windows::Forms::Form
    {
    public:
        Form1(void)
        {
            InitializeComponent();
        }

    protected:
        ~Form1()
        {
            runtimeReady = false;
            dispose_fonts(screenFonts);
            if (timer1 != nullptr) timer1->Stop();
            if (components != nullptr) delete components;
            if (actors != nullptr)
                for each (Image^ actor in actors) if (actor != nullptr) delete actor;
            if (badges != nullptr)
                for each (Label^ badge in badges) if (badge != nullptr && badge->Image != nullptr) { Image^ old = badge->Image; badge->Image=nullptr; delete old; }
            if (relicIcons != nullptr)
                for each (Image^ icon in relicIcons) if (icon != nullptr) delete icon;
            if (images != nullptr)
                for (int i = 0; i < images->Length; ++i)
                    if (images[i] != nullptr) delete images[i];
            if (loadedIcon != nullptr) delete loadedIcon;
            if (titleFont != nullptr) delete titleFont;
            if (headingFont != nullptr) delete headingFont;
            if (bodyFont != nullptr) delete bodyFont;
            if (legendFont != nullptr) delete legendFont;
            if (smallFont != nullptr) delete smallFont;
        }

    private:
        System::ComponentModel::IContainer^ components;
        System::Windows::Forms::Timer^ timer1;
        System::Windows::Forms::Label^ appTitleLabel;
        System::Windows::Forms::Label^ stageLabel;
        System::Windows::Forms::Label^ stateLabel;
        System::Windows::Forms::Label^ arenaTitleLabel;
        System::Windows::Forms::Label^ arenaHelpLabel;
        System::Windows::Forms::Label^ statusTitleLabel;
        System::Windows::Forms::Label^ hpLabel;
        System::Windows::Forms::Label^ armorLabel;
        System::Windows::Forms::Label^ waveLabel;
        System::Windows::Forms::Label^ lightningLabel;
        System::Windows::Forms::Label^ darkLabel;
        System::Windows::Forms::Label^ fusionStrip;
        System::Windows::Forms::Label^ footerLabel;
        System::Windows::Forms::Label^ choiceTitle;
        System::Windows::Forms::Label^ choiceHelp;
        System::Windows::Forms::Label^ electricDescription;
        System::Windows::Forms::Label^ frostDescription;
        System::Windows::Forms::Label^ darkDescription;
        System::Windows::Forms::Label^ choiceHintLabel;
        System::Windows::Forms::Label^ lockLabel;
        System::Windows::Forms::Button^ burstButton;

        System::Windows::Forms::Button^ pauseButton;
        System::Windows::Forms::Button^ artButton;
        System::Windows::Forms::Button^ restartButton;
        System::Windows::Forms::Button^ electricButton;
        System::Windows::Forms::Button^ frostButton;
        System::Windows::Forms::Button^ darkButton;
        System::Windows::Forms::Button^ endRestartButton;
        System::Windows::Forms::Panel^ statusPanel;
        System::Windows::Forms::Panel^ choicePanel;
        cli::array<Image^>^ relicIcons;
        cli::array<Label^>^ badges;
        int hurtTicks;
        cli::array<System::Drawing::Image^>^ images;
        cli::array<System::Drawing::Image^>^ actors;
        System::Drawing::Icon^ loadedIcon;
        System::Drawing::Font^ titleFont;
        System::Drawing::Font^ headingFont;
        System::Drawing::Font^ bodyFont;
        System::Drawing::Font^ legendFont;
        System::Drawing::Font^ smallFont;
        System::Windows::Forms::ToolTip^ gameToolTip;
        Button^ extrasButton;
        bool runtimeReady;
        Button^ screenButton;
        float viewScale;
        int viewX, viewY, layoutCount;
        bool fullScreen, switchingScreen, wasMaximized, screenKeyHeld;
        Rectangle savedWindow;
        cli::array<Control^>^ widgets;
        cli::array<Rectangle>^ originals;
        cli::array<System::Drawing::Font^>^ baseFonts;
        cli::array<System::Drawing::Font^>^ screenFonts;
        System::Windows::Forms::Button^ boostButton;
        System::Windows::Forms::Button^ firstDragon;
        System::Windows::Forms::Button^ secondDragon;
        System::Windows::Forms::Button^ demoButton;
        int finishTick;
        int finishPhase;
        bool burstKeyHeld;
        EventPanel^ eventPanel;
        bool showingEvent;
        int heldChoices;

#pragma region Windows Form Designer generated code
        // 此區只放 Designer 可序列化的控制項、固定屬性與事件；遊戲初始化在 Form1_Load。
        void InitializeComponent(void)
        {
            this->components = (gcnew System::ComponentModel::Container());
            this->timer1 = (gcnew System::Windows::Forms::Timer(this->components));
            this->appTitleLabel = (gcnew System::Windows::Forms::Label());
            this->stageLabel = (gcnew System::Windows::Forms::Label());
            this->stateLabel = (gcnew System::Windows::Forms::Label());
            this->arenaTitleLabel = (gcnew System::Windows::Forms::Label());
            this->arenaHelpLabel = (gcnew System::Windows::Forms::Label());
            this->statusTitleLabel = (gcnew System::Windows::Forms::Label());
            this->hpLabel = (gcnew System::Windows::Forms::Label());
            this->armorLabel = (gcnew System::Windows::Forms::Label());
            this->waveLabel = (gcnew System::Windows::Forms::Label());
            this->lightningLabel = (gcnew System::Windows::Forms::Label());
            this->darkLabel = (gcnew System::Windows::Forms::Label());
            this->fusionStrip = (gcnew System::Windows::Forms::Label());
            this->footerLabel = (gcnew System::Windows::Forms::Label());
            this->choiceTitle = (gcnew System::Windows::Forms::Label());
            this->choiceHelp = (gcnew System::Windows::Forms::Label());
            this->electricDescription = (gcnew System::Windows::Forms::Label());
            this->frostDescription = (gcnew System::Windows::Forms::Label());
            this->darkDescription = (gcnew System::Windows::Forms::Label());
            this->choiceHintLabel = (gcnew System::Windows::Forms::Label());
            this->lockLabel = (gcnew System::Windows::Forms::Label());
            this->burstButton = (gcnew System::Windows::Forms::Button());

            this->pauseButton = (gcnew System::Windows::Forms::Button());
            this->artButton = (gcnew System::Windows::Forms::Button());
            this->restartButton = (gcnew System::Windows::Forms::Button());
            this->electricButton = (gcnew System::Windows::Forms::Button());
            this->frostButton = (gcnew System::Windows::Forms::Button());
            this->darkButton = (gcnew System::Windows::Forms::Button());
            this->endRestartButton = (gcnew System::Windows::Forms::Button());
            this->statusPanel = (gcnew System::Windows::Forms::Panel());
            this->choicePanel = (gcnew System::Windows::Forms::Panel());
            this->statusPanel->SuspendLayout();
            this->choicePanel->SuspendLayout();
            this->SuspendLayout();
            // timer1
            this->timer1->Interval = 50;
            this->timer1->Tick += gcnew System::EventHandler(this, &Form1::timer1_Tick);
            // appTitleLabel
            this->appTitleLabel->AutoEllipsis = true;
            this->appTitleLabel->BackColor = System::Drawing::Color::FromArgb(0, 0, 0, 0);
            this->appTitleLabel->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei UI", 18.0F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point));
            this->appTitleLabel->ForeColor = System::Drawing::Color::FromArgb(255, 255, 255);
            this->appTitleLabel->Location = System::Drawing::Point(24, 18);
            this->appTitleLabel->Name = L"appTitleLabel";
            this->appTitleLabel->Size = System::Drawing::Size(245, 34);
            this->appTitleLabel->TabIndex = 0;
            this->appTitleLabel->Text = L"ORB ROGUE";
            // stageLabel
            this->stageLabel->AutoEllipsis = true;
            this->stageLabel->BackColor = System::Drawing::Color::FromArgb(0, 0, 0, 0);
            this->stageLabel->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei UI", 12.0F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point));
            this->stageLabel->ForeColor = System::Drawing::Color::FromArgb(91, 220, 231);
            this->stageLabel->Location = System::Drawing::Point(450, 24);
            this->stageLabel->Name = L"stageLabel";
            this->stageLabel->Size = System::Drawing::Size(280, 28);
            this->stageLabel->TabIndex = 2;
            this->stageLabel->Text = L"第一關";
            // stateLabel
            this->stateLabel->AutoEllipsis = true;
            this->stateLabel->BackColor = System::Drawing::Color::FromArgb(0, 0, 0, 0);
            this->stateLabel->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei UI", 10.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point));
            this->stateLabel->ForeColor = System::Drawing::Color::FromArgb(91, 220, 231);
            this->stateLabel->Location = System::Drawing::Point(740, 28);
            this->stateLabel->Name = L"stateLabel";
            this->stateLabel->Size = System::Drawing::Size(145, 25);
            this->stateLabel->TabIndex = 3;
            this->stateLabel->Text = L"開局選卡中";
            // arenaTitleLabel
            this->arenaTitleLabel->AutoEllipsis = true;
            this->arenaTitleLabel->BackColor = System::Drawing::Color::FromArgb(0, 0, 0, 0);
            this->arenaTitleLabel->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei UI", 12.0F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point));
            this->arenaTitleLabel->ForeColor = System::Drawing::Color::FromArgb(255, 255, 255);
            this->arenaTitleLabel->Location = System::Drawing::Point(25, 202);
            this->arenaTitleLabel->Name = L"arenaTitleLabel";
            this->arenaTitleLabel->Size = System::Drawing::Size(90, 24);
            this->arenaTitleLabel->TabIndex = 4;
            this->arenaTitleLabel->Text = L"戰場";
            // arenaHelpLabel
            this->arenaHelpLabel->AutoEllipsis = true;
            this->arenaHelpLabel->BackColor = System::Drawing::Color::FromArgb(0, 0, 0, 0);
            this->arenaHelpLabel->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei UI", 9.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point));
            this->arenaHelpLabel->ForeColor = System::Drawing::Color::FromArgb(150, 169, 192);
            this->arenaHelpLabel->Location = System::Drawing::Point(130, 204);
            this->arenaHelpLabel->Name = L"arenaHelpLabel";
            this->arenaHelpLabel->Size = System::Drawing::Size(650, 22);
            this->arenaHelpLabel->TabIndex = 5;
            this->arenaHelpLabel->Text = L"點擊戰場移動，射程內自動攻擊。";
            // statusTitleLabel
            this->statusTitleLabel->AutoEllipsis = true;
            this->statusTitleLabel->BackColor = System::Drawing::Color::FromArgb(0, 0, 0, 0);
            this->statusTitleLabel->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei UI", 12.0F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point));
            this->statusTitleLabel->ForeColor = System::Drawing::Color::FromArgb(255, 255, 255);
            this->statusTitleLabel->Location = System::Drawing::Point(18, 15);
            this->statusTitleLabel->Name = L"statusTitleLabel";
            this->statusTitleLabel->Size = System::Drawing::Size(250, 30);
            this->statusTitleLabel->TabIndex = 6;
            this->statusTitleLabel->Text = L"角色狀態";
            // hpLabel
            this->hpLabel->AutoEllipsis = true;
            this->hpLabel->BackColor = System::Drawing::Color::FromArgb(0, 0, 0, 0);
            this->hpLabel->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei UI", 10.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point));
            this->hpLabel->ForeColor = System::Drawing::Color::FromArgb(91, 220, 231);
            this->hpLabel->Location = System::Drawing::Point(18, 77);
            this->hpLabel->Name = L"hpLabel";
            this->hpLabel->Size = System::Drawing::Size(250, 26);
            this->hpLabel->TabIndex = 7;
            this->hpLabel->Text = L"生命";
            // armorLabel
            this->armorLabel->AutoEllipsis = true;
            this->armorLabel->BackColor = System::Drawing::Color::FromArgb(0, 0, 0, 0);
            this->armorLabel->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei UI", 12.0F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point));
            this->armorLabel->ForeColor = System::Drawing::Color::FromArgb(144, 212, 254);
            this->armorLabel->Location = System::Drawing::Point(18, 139);
            this->armorLabel->Name = L"armorLabel";
            this->armorLabel->Size = System::Drawing::Size(250, 30);
            this->armorLabel->TabIndex = 8;
            this->armorLabel->Text = L"護甲：0";
            // waveLabel
            this->waveLabel->AutoEllipsis = true;
            this->waveLabel->BackColor = System::Drawing::Color::FromArgb(0, 0, 0, 0);
            this->waveLabel->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei UI", 10.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point));
            this->waveLabel->ForeColor = System::Drawing::Color::FromArgb(255, 255, 255);
            this->waveLabel->Location = System::Drawing::Point(18, 184);
            this->waveLabel->Name = L"waveLabel";
            this->waveLabel->Size = System::Drawing::Size(250, 28);
            this->waveLabel->TabIndex = 9;
            this->waveLabel->Text = L"第 1 波";
            // lightningLabel
            this->lightningLabel->AutoEllipsis = true;
            this->lightningLabel->BackColor = System::Drawing::Color::FromArgb(0, 0, 0, 0);
            this->lightningLabel->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei UI", 12.0F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point));
            this->lightningLabel->ForeColor = System::Drawing::Color::FromArgb(251, 215, 111);
            this->lightningLabel->Location = System::Drawing::Point(18, 230);
            this->lightningLabel->Name = L"lightningLabel";
            this->lightningLabel->Size = System::Drawing::Size(250, 28);
            this->lightningLabel->TabIndex = 10;
            this->lightningLabel->Text = L"電圈層數：0";
            // darkLabel
            this->darkLabel->AutoEllipsis = true;
            this->darkLabel->BackColor = System::Drawing::Color::FromArgb(0, 0, 0, 0);
            this->darkLabel->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei UI", 12.0F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point));
            this->darkLabel->ForeColor = System::Drawing::Color::FromArgb(193, 161, 255);
            this->darkLabel->Location = System::Drawing::Point(18, 270);
            this->darkLabel->Name = L"darkLabel";
            this->darkLabel->Size = System::Drawing::Size(250, 28);
            this->darkLabel->TabIndex = 11;
            this->darkLabel->Text = L"待命黑球：0";
            // fusionStrip
            this->fusionStrip->AutoEllipsis = true;
            this->fusionStrip->BackColor = System::Drawing::Color::FromArgb(0, 0, 0, 0);
            this->fusionStrip->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei UI", 9.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point));
            this->fusionStrip->ForeColor = System::Drawing::Color::FromArgb(150, 169, 192);
            this->fusionStrip->Location = System::Drawing::Point(18, 304);
            this->fusionStrip->Name = L"fusionStrip";
            this->fusionStrip->Size = System::Drawing::Size(250, 85);
            this->fusionStrip->TabIndex = 12;
            this->fusionStrip->Text = L"";
            // footerLabel
            this->footerLabel->AutoEllipsis = true;
            this->footerLabel->BackColor = System::Drawing::Color::FromArgb(0, 0, 0, 0);
            this->footerLabel->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei UI", 9.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point));
            this->footerLabel->ForeColor = System::Drawing::Color::FromArgb(150, 169, 192);
            this->footerLabel->Location = System::Drawing::Point(25, 709);
            this->footerLabel->Name = L"footerLabel";
            this->footerLabel->Size = System::Drawing::Size(1068, 46);
            this->footerLabel->TabIndex = 14;
            this->footerLabel->Text = L"SPACE 暫停 / 繼續    R 重開    1 / 2 / 3 選卡";
            // choiceTitle
            this->choiceTitle->AutoEllipsis = true;
            this->choiceTitle->BackColor = System::Drawing::Color::FromArgb(0, 0, 0, 0);
            this->choiceTitle->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei UI", 18.0F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point));
            this->choiceTitle->ForeColor = System::Drawing::Color::FromArgb(255, 255, 255);
            this->choiceTitle->Location = System::Drawing::Point(24, 18);
            this->choiceTitle->Name = L"choiceTitle";
            this->choiceTitle->Size = System::Drawing::Size(932, 40);
            this->choiceTitle->TabIndex = 15;
            this->choiceTitle->Text = L"開局選球・選擇起手組合";
            // choiceHelp
            this->choiceHelp->AutoEllipsis = true;
            this->choiceHelp->BackColor = System::Drawing::Color::FromArgb(0, 0, 0, 0);
            this->choiceHelp->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei UI", 10.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point));
            this->choiceHelp->ForeColor = System::Drawing::Color::FromArgb(150, 169, 192);
            this->choiceHelp->Location = System::Drawing::Point(26, 72);
            this->choiceHelp->Name = L"choiceHelp";
            this->choiceHelp->Size = System::Drawing::Size(930, 50);
            this->choiceHelp->TabIndex = 16;
            this->choiceHelp->Text = L"免費選擇一張卡，推入兩顆球後開始戰鬥。";
            // electricDescription
            this->electricDescription->AutoEllipsis = true;
            this->electricDescription->BackColor = System::Drawing::Color::FromArgb(0, 0, 0, 0);
            this->electricDescription->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei UI", 10.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point));
            this->electricDescription->ForeColor = System::Drawing::Color::FromArgb(251, 215, 111);
            this->electricDescription->Location = System::Drawing::Point(36, 219);
            this->electricDescription->Name = L"electricDescription";
            this->electricDescription->Size = System::Drawing::Size(268, 148);
            this->electricDescription->TabIndex = 17;
            this->electricDescription->Text = L"推出電球時\r\n形成跟隨角色的持續電圈。\r\n推出越多顆，電圈傷害越高。";
            // frostDescription
            this->frostDescription->AutoEllipsis = true;
            this->frostDescription->BackColor = System::Drawing::Color::FromArgb(0, 0, 0, 0);
            this->frostDescription->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei UI", 10.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point));
            this->frostDescription->ForeColor = System::Drawing::Color::FromArgb(144, 212, 254);
            this->frostDescription->Location = System::Drawing::Point(356, 219);
            this->frostDescription->Name = L"frostDescription";
            this->frostDescription->Size = System::Drawing::Size(268, 148);
            this->frostDescription->TabIndex = 18;
            this->frostDescription->Text = L"推出冰球時\r\n獲得護甲；護甲存在時，\r\n普通攻擊會附加持續傷害。";
            // darkDescription
            this->darkDescription->AutoEllipsis = true;
            this->darkDescription->BackColor = System::Drawing::Color::FromArgb(0, 0, 0, 0);
            this->darkDescription->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei UI", 10.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point));
            this->darkDescription->ForeColor = System::Drawing::Color::FromArgb(193, 161, 255);
            this->darkDescription->Location = System::Drawing::Point(676, 219);
            this->darkDescription->Name = L"darkDescription";
            this->darkDescription->Size = System::Drawing::Size(268, 148);
            this->darkDescription->TabIndex = 19;
            this->darkDescription->Text = L"推出黑球後可按 E 引爆。\r\n對低血量目標造成額外傷害。";
            // choiceHintLabel
            this->choiceHintLabel->AutoEllipsis = true;
            this->choiceHintLabel->BackColor = System::Drawing::Color::FromArgb(0, 0, 0, 0);
            this->choiceHintLabel->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei UI", 9.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point));
            this->choiceHintLabel->ForeColor = System::Drawing::Color::FromArgb(150, 169, 192);
            this->choiceHintLabel->Location = System::Drawing::Point(26, 385);
            this->choiceHintLabel->Name = L"choiceHintLabel";
            this->choiceHintLabel->Size = System::Drawing::Size(928, 36);
            this->choiceHintLabel->TabIndex = 20;
            this->choiceHintLabel->Text = L"球位已滿時，新球會推出最左邊的舊球，並觸發舊球效果。";
            // lockLabel
            this->lockLabel->BackColor = System::Drawing::Color::FromArgb(20, 51, 66);
            this->lockLabel->ForeColor = System::Drawing::Color::FromArgb(99, 231, 225);
            this->lockLabel->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
            this->lockLabel->Location = System::Drawing::Point(18, 404);
            this->lockLabel->Size = System::Drawing::Size(250, 34);
            this->lockLabel->Name = L"lockLabel";
            this->lockLabel->Text = L"左右鍵移動  /  自動攻擊";
            // burstButton
            this->burstButton->BackColor = System::Drawing::Color::FromArgb(82, 53, 132);
            this->burstButton->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->burstButton->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(170, 138, 234);
            this->burstButton->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei UI", 11.0F, System::Drawing::FontStyle::Bold));
            this->burstButton->ForeColor = System::Drawing::Color::White;
            this->burstButton->Location = System::Drawing::Point(750, 108);
            this->burstButton->Name = L"burstButton";
            this->burstButton->Size = System::Drawing::Size(327, 43);
            this->burstButton->TabIndex = 32;
            this->burstButton->Text = L"E    黑球引爆  × 0";
            this->burstButton->UseVisualStyleBackColor = false;
            this->burstButton->Click += gcnew System::EventHandler(this, &Form1::burstButton_Click);

            // artButton
            this->artButton->BackColor = System::Drawing::Color::FromArgb(22, 49, 66);
            this->artButton->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(50, 132, 150);
            this->artButton->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->artButton->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei UI", 10.0F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point));
            this->artButton->ForeColor = System::Drawing::Color::FromArgb(115, 226, 232);
            this->artButton->Location = System::Drawing::Point(276, 15);
            this->artButton->Name = L"artButton";
            this->artButton->Size = System::Drawing::Size(147, 36);
            this->artButton->TabIndex = 31;
            this->artButton->Text = L"角色換圖    F2";
            this->artButton->UseVisualStyleBackColor = false;
            this->artButton->Click += gcnew System::EventHandler(this, &Form1::artButton_Click);
            // pauseButton
            this->pauseButton->BackColor = System::Drawing::Color::FromArgb(33, 51, 73);
            this->pauseButton->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(81, 108, 137);
            this->pauseButton->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->pauseButton->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei UI", 12.0F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point));
            this->pauseButton->ForeColor = System::Drawing::Color::FromArgb(255, 255, 255);
            this->pauseButton->Location = System::Drawing::Point(896, 22);
            this->pauseButton->Name = L"pauseButton";
            this->pauseButton->Size = System::Drawing::Size(92, 38);
            this->pauseButton->TabIndex = 21;
            this->pauseButton->Text = L"暫停";
            this->pauseButton->UseVisualStyleBackColor = false;
            this->pauseButton->Click += gcnew System::EventHandler(this, &Form1::pauseButton_Click);
            // restartButton
            this->restartButton->BackColor = System::Drawing::Color::FromArgb(33, 51, 73);
            this->restartButton->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(81, 108, 137);
            this->restartButton->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->restartButton->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei UI", 12.0F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point));
            this->restartButton->ForeColor = System::Drawing::Color::FromArgb(255, 255, 255);
            this->restartButton->Location = System::Drawing::Point(998, 22);
            this->restartButton->Name = L"restartButton";
            this->restartButton->Size = System::Drawing::Size(98, 38);
            this->restartButton->TabIndex = 22;
            this->restartButton->Text = L"重新開始";
            this->restartButton->UseVisualStyleBackColor = false;
            this->restartButton->Click += gcnew System::EventHandler(this, &Form1::restartButton_Click);
            // electricButton
            this->electricButton->BackColor = System::Drawing::Color::FromArgb(87, 70, 31);
            this->electricButton->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(81, 108, 137);
            this->electricButton->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->electricButton->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei UI", 12.0F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point));
            this->electricButton->ForeColor = System::Drawing::Color::FromArgb(255, 255, 255);
            this->electricButton->Location = System::Drawing::Point(24, 133);
            this->electricButton->Name = L"electricButton";
            this->electricButton->Size = System::Drawing::Size(294, 64);
            this->electricButton->TabIndex = 23;
            this->electricButton->Text = L"1  推入 2 顆電球";
            this->electricButton->UseVisualStyleBackColor = false;
            this->electricButton->Click += gcnew System::EventHandler(this, &Form1::electricButton_Click);
            // frostButton
            this->frostButton->BackColor = System::Drawing::Color::FromArgb(35, 65, 87);
            this->frostButton->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(81, 108, 137);
            this->frostButton->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->frostButton->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei UI", 12.0F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point));
            this->frostButton->ForeColor = System::Drawing::Color::FromArgb(255, 255, 255);
            this->frostButton->Location = System::Drawing::Point(344, 133);
            this->frostButton->Name = L"frostButton";
            this->frostButton->Size = System::Drawing::Size(294, 64);
            this->frostButton->TabIndex = 24;
            this->frostButton->Text = L"2  推入 2 顆冰球";
            this->frostButton->UseVisualStyleBackColor = false;
            this->frostButton->Click += gcnew System::EventHandler(this, &Form1::frostButton_Click);
            // darkButton
            this->darkButton->BackColor = System::Drawing::Color::FromArgb(65, 47, 92);
            this->darkButton->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(81, 108, 137);
            this->darkButton->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->darkButton->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei UI", 12.0F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point));
            this->darkButton->ForeColor = System::Drawing::Color::FromArgb(255, 255, 255);
            this->darkButton->Location = System::Drawing::Point(664, 133);
            this->darkButton->Name = L"darkButton";
            this->darkButton->Size = System::Drawing::Size(294, 64);
            this->darkButton->TabIndex = 25;
            this->darkButton->Text = L"3  推入 2 顆黑球";
            this->darkButton->UseVisualStyleBackColor = false;
            this->darkButton->Click += gcnew System::EventHandler(this, &Form1::darkButton_Click);
            // endRestartButton
            this->endRestartButton->BackColor = System::Drawing::Color::FromArgb(32, 95, 110);
            this->endRestartButton->FlatAppearance->BorderColor = System::Drawing::Color::FromArgb(81, 108, 137);
            this->endRestartButton->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->endRestartButton->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei UI", 12.0F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point));
            this->endRestartButton->ForeColor = System::Drawing::Color::FromArgb(255, 255, 255);
            this->endRestartButton->Location = System::Drawing::Point(343, 246);
            this->endRestartButton->Name = L"endRestartButton";
            this->endRestartButton->Size = System::Drawing::Size(294, 65);
            this->endRestartButton->TabIndex = 26;
            this->endRestartButton->Text = L"重新開始 / R";
            this->endRestartButton->UseVisualStyleBackColor = false;
            this->endRestartButton->Click += gcnew System::EventHandler(this, &Form1::restartButton_Click);
            this->endRestartButton->Visible = false;
            // statusPanel
            this->statusPanel->BackColor = System::Drawing::Color::FromArgb(19, 32, 50);
            this->statusPanel->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
            this->statusPanel->Controls->Add(this->statusTitleLabel);
            this->statusPanel->Controls->Add(this->hpLabel);
            this->statusPanel->Controls->Add(this->armorLabel);
            this->statusPanel->Controls->Add(this->waveLabel);
            this->statusPanel->Controls->Add(this->lightningLabel);
            this->statusPanel->Controls->Add(this->darkLabel);
            this->statusPanel->Controls->Add(this->fusionStrip);
            this->statusPanel->Controls->Add(this->lockLabel);
            this->statusPanel->Location = System::Drawing::Point(808, 224);
            this->statusPanel->Name = L"statusPanel";
            this->statusPanel->Size = System::Drawing::Size(288, 456);
            this->statusPanel->TabIndex = 29;
            // choicePanel
            this->choicePanel->BackColor = System::Drawing::Color::FromArgb(23, 38, 59);
            this->choicePanel->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
            this->choicePanel->Controls->Add(this->choiceTitle);
            this->choicePanel->Controls->Add(this->choiceHelp);
            this->choicePanel->Controls->Add(this->electricDescription);
            this->choicePanel->Controls->Add(this->frostDescription);
            this->choicePanel->Controls->Add(this->darkDescription);
            this->choicePanel->Controls->Add(this->choiceHintLabel);
            this->choicePanel->Controls->Add(this->electricButton);
            this->choicePanel->Controls->Add(this->frostButton);
            this->choicePanel->Controls->Add(this->darkButton);
            this->choicePanel->Controls->Add(this->endRestartButton);
            this->choicePanel->Location = System::Drawing::Point(68, 229);
            this->choicePanel->Name = L"choicePanel";
            this->choicePanel->Size = System::Drawing::Size(984, 440);
            this->choicePanel->TabIndex = 30;
            this->choicePanel->Visible = false;
            // Form1
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::None;
            this->BackColor = System::Drawing::Color::FromArgb(12, 20, 34);
            this->ClientSize = System::Drawing::Size(1120, 780);
            this->Controls->Add(this->appTitleLabel);
            this->Controls->Add(this->stageLabel);
            this->Controls->Add(this->stateLabel);
            this->Controls->Add(this->arenaTitleLabel);
            this->Controls->Add(this->arenaHelpLabel);
            this->Controls->Add(this->footerLabel);
            this->Controls->Add(this->pauseButton);
            this->Controls->Add(this->artButton);
            this->Controls->Add(this->burstButton);

            this->Controls->Add(this->restartButton);
            this->Controls->Add(this->statusPanel);
            this->Controls->Add(this->choicePanel);
            this->DoubleBuffered = true;
            this->Font = (gcnew System::Drawing::Font(L"Microsoft JhengHei UI", 10.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point));
            this->ForeColor = System::Drawing::Color::FromArgb(232, 239, 249);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::Sizable;
            this->KeyPreview = true;
            this->MaximizeBox = true;
            this->Name = L"Form1";
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
            this->Text = L"Orb Rogue | C++/CLI WinForms Demo";
            this->Load += gcnew System::EventHandler(this, &Form1::Form1_Load);
            this->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &Form1::Form1_Paint);
            this->KeyDown += gcnew System::Windows::Forms::KeyEventHandler(this, &Form1::Form1_KeyDown);
            this->KeyUp += gcnew System::Windows::Forms::KeyEventHandler(this, &Form1::Form1_KeyUp);
            this->Deactivate += gcnew System::EventHandler(this, &Form1::Form1_Deactivate);
            this->MouseDown += gcnew System::Windows::Forms::MouseEventHandler(this, &Form1::Form1_MouseDown);
            this->burstButton->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &Form1::disabledButton_Paint);

            this->pauseButton->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &Form1::disabledButton_Paint);
            this->statusPanel->ResumeLayout(false);
            this->choicePanel->ResumeLayout(false);
            this->ResumeLayout(false);
        }
#pragma endregion

        int px(int value);
        void capture_controls(Control^ parentControl);
        void setup_display();
        void dispose_fonts(cli::array<System::Drawing::Font^>^ fonts);
        void display_resize(Object^ sender,EventArgs^ e);
        void switch_screen(Object^ sender,EventArgs^ e);
        // Drawing.cpp
        Color muted();
        Color cyan();
        Color electric();
        Color frost();
        Color purple();
        Color orb_color(int kind);
        PointF screen_point(float x, float y);
        void fill_rectangle(Graphics^ g, Color color, Rectangle bounds);
        void draw_fusion(Graphics^ g, int i, float x, float y, bool compact);
        void draw_text(Graphics^ g, String^ text, System::Drawing::Font^ font, Color color, float x, float y);
        void draw_image_fit(Graphics^ g, Image^ image, RectangleF bounds);
        void draw_orb(Graphics^ g, int kind, float x, float y, float radius);

        // ShopView.cpp
        Button^ shop_control(int x,String^ label);
        void shop_control_click(Object^ sender,EventArgs^);
        void extras_item(Button^ b,Label^ note,int slot);
        void shop_item(Button^ button, Label^ label, int slot, String^ title, String^ info);
        void element_item(Button^ button, Label^ label, int kind, int lv, String^ info);
        String^ forge_effect(int id);
        void show_shop();

        // CardView.cpp
        String^ evolution_name(int k,int branch);
        String^ evolution_info(int k,int branch);
        void show_evolution();
        String^ card_name(int id);
        String^ orb_name(int kind);
        String^ card_push_order(int id);
        String^ card_description(int id);
        void refresh_offer(System::Windows::Forms::Button^ button,
            System::Windows::Forms::Label^ description, int slot);
        String^ usage(int id);
        Label^ book_label(Control^ owner,String^ text,int x,int y,int w,int h,Drawing::Font^ font,Color ink);
        void open_cards(Object^,EventArgs^);
        int acquired_card_count();
        void refresh_build_tooltips();

        // Hud.cpp
        void show_difficulty();
        String^ combat_time();
        String^ stage_name();
        System::Void disabledButton_Paint(System::Object^ sender, PaintEventArgs^ e);
        void refresh_combat_controls();
        String^ dark_status();
        void refresh_game_ui();
        void refresh_battle_hud();
        void refresh_encounter_details();
        void show_build_details(Object^ sender, EventArgs^ e);
        void show_enemy_details(Object^ sender, EventArgs^ e);
        void refresh_footer();

        // Results.cpp
        void result_paint(Object^,PaintEventArgs^ e);
        bool finishing();
        void reveal_result();
        void skip_finish();
        float finish_ramp(int first,int last);
        void draw_finish(Graphics^ g,Rectangle arena,PointF player);

        // Form1.cpp
        System::Void Form1_Load(System::Object^ sender, System::EventArgs^ e);
        Image^ load_one_image(String^ filename);
        Image^ prepare_sprite(Image^ source,int size,int tint);
        void load_actor_images();
        void load_game_images();
        System::Void timer1_Tick(System::Object^ sender, System::EventArgs^ e);
        void set_detail(System::Windows::Forms::Control^ control, String^ text);

        // EnemyView.cpp
        String^ kind_name(int kind);
        String^ dragon_name(int id);
        String^ dragon_trait(int id);
        String^ enemy_name(int index);
        String^ skill_text(int kind);
        String^ active_skill(int index);
        String^ wave_preview(int stage, int wave);
        Color enemy_color(int index);
        String^ elite_forecast(int index);
        String^ escape_tip();
        String^ boss_prompt();
        void refresh_encounter_ui();

        // EventView.cpp
        String^ event_name(int kind);
        String^ event_relic_effect();
        void event_option(int i, String^ label, String^ note, String^ hint);
        String^ payment_info(int cost, bool life);
        void show_event();
        String^ event_receipt();

        void load_relic_icons();
        void fusion_click(Object^ sender, MouseEventArgs^ e);
        void open_fusions(int selected);
        void fusion_row(Form^ view, int index, bool selected);
        void paint_fusions(Object^ sender, PaintEventArgs^ e);
        void draw_wallet(Graphics^ g);
        void draw_range_legend(Graphics^ g);
        void paint_meters(Object^ sender, PaintEventArgs^ e);
        void draw_meter(Graphics^ g, int x, int y, int w, int h, bool shield);
        void draw_vitals(Graphics^ g, PointF player);
        bool low_health();
        // RelicView.cpp
        String^ relic_name(int id);
        String^ relic_info(int id);
        String^ tier_name(int id);
        void relic_button(Button^ button, Label^ description, int slot);
        void refresh_relics();

        // Input.cpp
        System::Void electricButton_Click(System::Object^ sender, System::EventArgs^ e);
        System::Void frostButton_Click(System::Object^ sender, System::EventArgs^ e);
        System::Void darkButton_Click(System::Object^ sender, System::EventArgs^ e);
        void select_offer(int slot);
        System::Void pauseButton_Click(System::Object^ sender, System::EventArgs^ e);
        System::Void restartButton_Click(System::Object^ sender, System::EventArgs^ e);
        System::Void artButton_Click(System::Object^, System::EventArgs^);
        System::Void burstButton_Click(System::Object^, System::EventArgs^);
        System::Void Form1_MouseDown(System::Object^, MouseEventArgs^ e);
        System::Void Form1_Deactivate(System::Object^, System::EventArgs^);
        int choice_slot(Keys key);
        System::Void Form1_KeyUp(System::Object^, KeyEventArgs^ e);
        System::Void Form1_KeyDown(System::Object^ sender, KeyEventArgs^ e);

        // ProjectileView.cpp
        Color bolt_color(int style);
        void halo(Graphics^ g, PointF p, float r, Color tint, float width);
        PointF polar(PointF center, float r, double a);
        void fx_streak(Graphics^ g, PointF a, PointF b, Color ink, float width);
        void fx_burst(Graphics^ g, PointF c, Color ink, float progress, float radius, int count);
        void enemy_effect(Graphics^ g, int i);
        void elite_effect(Graphics^ g, float scale);
        void dragon_effect(Graphics^ g, float scale);
        void dragon_field(Graphics^ g, float scale, bool follow, float progress, bool warning);
        void draw_barrage(Graphics^ g, PointF player, float scale);

        // BossView.cpp
        void draw_follow(Graphics^ g,float scale);
        void draw_danger(Graphics^ g,float scale);
        Color dragon_color();
        void draw_dragon_panel(Graphics^ g);

        // Battlefield.cpp
        void draw_defeated(Graphics^ g);
        void sync_demo();
        Button^ challenge_button(int x);
        void challenge_click(Object^ sender,EventArgs^ e);
        void boost_click(Object^ sender,EventArgs^ e);
        System::Void demo_click(System::Object^ sender, System::EventArgs^ e);
        void draw_orders(Graphics^ g,PointF player,float scale);
        System::Void Form1_Paint(System::Object^ sender, PaintEventArgs^ e);

        // OrbEffects.cpp
        void element_fx(Graphics^ g, PointF player, float scale);

        // ActorView.cpp
        void draw_actor(Graphics^ g, float x, float y, float hp, float maxHP, int index);
    };
}
