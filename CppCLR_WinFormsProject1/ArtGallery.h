#pragma once
#include "ActorArt.h"

namespace CppCLRWinFormsProject {
    // F2 對話框不讀寫 GameSession。關閉時由主視窗重新讀圖。
    public ref class ArtGallery sealed : public Form
    {
    private:
        array<String^>^ names;
        array<Image^>^ art;
        array<Button^>^ cells;
        array<int>^ order;
        int selected;
        Label ^heading, ^filenameLabel, ^skillTitle, ^skillNote, ^hint;
        PictureBox^ preview;
        Button^ reset;
        Drawing::Font ^big, ^bold, ^small;

        Color panelColor() { return Color::FromArgb(22, 38, 56); }
        Color muted() { return Color::FromArgb(166, 187, 207); }
        Color accent(int slot)
        {
            if (slot == ActorArt::Player) return Color::FromArgb(95, 232, 222);
            if (slot == ActorArt::Boss) return Color::FromArgb(255, 177, 108);
            if (slot == 4 || slot == 9 || slot == 10) return Color::FromArgb(203, 172, 255);
            return Color::FromArgb(150, 191, 224);
        }

        String^ group(int slot)
        {
            if (slot == ActorArt::Player) return L"主角";
            if (slot == ActorArt::Boss) return L"第三關最終 Boss";
            if (slot == 4 || slot == 9 || slot == 10) return L"精英";
            return L"小怪";
        }

        void showSkill(String^ title, String^ note)
        {
            skillTitle->Text = title;
            skillTitle->ForeColor = accent(selected);
            skillNote->Text = note;
        }

        void updateSkill()
        {
            if (selected == ActorArt::Player)
            {
                showSkill(L"元素球", L"球位已滿時再推入元素球，\r\n會觸發最左邊那顆球的效果。");
                return;
            }
            if (selected == ActorArt::Boss)
            {
                showSkill(L"隨機首領", L"走位避開彈頭與地面預警。\r\n紅龍側移，白龍進內圈，影龍斜走。");
                return;
            }
            // 用敵人編號對應技能，不受圖鑑格子排列順序影響。
            switch (selected - ActorArt::enemySlot(0))
            {
            case 0: showSkill(L"迷蹤", L"首次掃射後瞬移"); break;
            case 1: showSkill(L"連襲", L"主動雙發，間隔 450 毫秒"); break;
            case 2: showSkill(L"硬甲", L"前三次普攻減傷 40%，首輪傷害 +3"); break;
            case 3: showSkill(L"護核", L"每兩輪格擋一次，每第三輪 +2。\r\n震波蓄力時離開紅圈。"); break;
            case 4: showSkill(L"汲血", L"主動攻擊兩次回 4 生命"); break;
            case 5: showSkill(L"萌生", L"半血回復 10%，彈幕增至八發"); break;
            case 6: showSkill(L"蓄雷", L"主動攻擊每第三發 +3"); break;
            case 7: showSkill(L"裂殼", L"半血裂殼，彈幕增至七發，傷害 −2"); break;
            case 8: showSkill(L"追牙", L"每兩輪或狂暴時多射三發。\r\n突進前橫移離開紅線。"); break;
            case 9: showSkill(L"碎岩", L"第三發 +5。落石鎖定舊位置，\r\n預警時走出紅圈。"); break;
            default: showSkill(L"", L""); break;
            }
        }

        Label^ label(Control^ parent, String^ caption, Drawing::Font^ font, Color color,
            int x, int y, int w, int h, ContentAlignment align)
        {
            Label^ l = gcnew Label();
            l->Text = caption;
            l->TextAlign = align;
            l->Font = font;
            l->ForeColor = color;
            l->BackColor = Color::Transparent;
            l->SetBounds(x,y,w,h);
            parent->Controls->Add(l);
            return l;
        }

        Button^ button(Control^ parent, String^ caption, int x, int y, int w, int h, EventHandler^ handler)
        {
            Button^ b = gcnew Button();
            b->SetBounds(x,y,w,h);
            b->Text = caption;
            b->Font = bold;
            b->BackColor = panelColor();
            b->ForeColor = Color::White;
            b->FlatStyle = FlatStyle::Flat;
            b->FlatAppearance->BorderColor = Color::FromArgb(54, 79, 106);
            b->FlatAppearance->MouseOverBackColor = Color::FromArgb(35, 57, 79);
            b->Click += handler;
            parent->Controls->Add(b);
            return b;
        }

        void paintCell(Object^ sender, PaintEventArgs^ e)
        {
            Button^ b = safe_cast<Button^>(sender);
            int slot = safe_cast<int>(b->Tag);
            Graphics^ g = e->Graphics;
            int w = b->ClientSize.Width;
            TextFormatFlags fmt = TextFormatFlags::HorizontalCenter | TextFormatFlags::VerticalCenter |
                TextFormatFlags::NoPadding | TextFormatFlags::SingleLine;
            TextRenderer::DrawText(g,group(slot),small,Rectangle(1,6,w-2,19),accent(slot),fmt);
            if (art[slot] != nullptr)
            {
                Image^ img = art[slot];
                float scale = Math::Min(108.0f / img->Width, 82.0f / img->Height);
                float iw = img->Width * scale, ih = img->Height * scale;
                g->InterpolationMode = Drawing2D::InterpolationMode::HighQualityBicubic;
                g->PixelOffsetMode = Drawing2D::PixelOffsetMode::Half;
                g->DrawImage(img, RectangleF((w-iw)*0.5f, 69-ih*0.5f, iw, ih));
            }
            else TextRenderer::DrawText(g,L"尚未放圖",small,Rectangle(0,28,w,82),muted(),fmt);
            TextRenderer::DrawText(g,names[slot],bold,Rectangle(1,114,w-2,25),Color::White,fmt);
        }

        void activate(int slot)
        {
            selected = slot;
            for (int i = 0; i < cells->Length; ++i)
            {
                bool active = i == slot;
                cells[i]->FlatAppearance->BorderColor = active ? accent(i) : Color::FromArgb(42,62,84);
                cells[i]->FlatAppearance->BorderSize = active ? 2 : 1;
                cells[i]->BackColor = active ? Color::FromArgb(32,56,78) : panelColor();
                cells[i]->Invalidate();
            }
            preview->Image = art[slot];
            heading->Text = names[slot];
            heading->ForeColor = accent(slot);
            updateSkill();
            bool exists = File::Exists(ActorArt::path(slot));
            String^ version = L"預設";
            if (exists)
            {
                Bitmap^ custom = ActorArt::read(ActorArt::path(slot));
                version = custom == nullptr ? L"自訂檔無效" : L"自訂";
                if (custom != nullptr) delete custom;
            }
            if (art[slot] == nullptr) version = L"缺圖";
            filenameLabel->Text = ActorArt::filename(slot) + L"  ·  " + version;
            reset->Enabled = exists;
            reset->ForeColor = exists ? Color::White : muted();
            reset->BackColor = exists ? panelColor() : Color::FromArgb(116,134,152);
            hint->Text = L"建議使用透明背景的 PNG。";
        }

        void selectCell(Object^ sender, EventArgs^)
        {
            activate(safe_cast<int>(safe_cast<Button^>(sender)->Tag));
        }

        void updateSlot()
        {
            preview->Image = nullptr;
            if (art[selected] != nullptr) delete art[selected];
            art[selected] = ActorArt::load(selected);
            activate(selected);
        }

        void chooseImage(Object^, EventArgs^)
        {
            OpenFileDialog^ dlg = gcnew OpenFileDialog();
            dlg->Title = L"更換圖片  ·  " + names[selected];
            dlg->Filter = L"PNG 圖片 (*.png)|*.png";
            dlg->RestoreDirectory = true;
            try
            {
                if (dlg->ShowDialog(this) != System::Windows::Forms::DialogResult::OK) return;
                ActorArt::install(selected, dlg->FileName);
                updateSlot();
                hint->Text = L"已儲存，回到遊戲即可套用。";
            }
            catch (Exception^ ex)
            {
                MessageBox::Show(this,ex->Message,L"無法更換圖片",MessageBoxButtons::OK,MessageBoxIcon::Warning);
            }
            finally { delete dlg; }
        }

        void restoreDefault(Object^, EventArgs^)
        {
            try
            {
                ActorArt::restore(selected);
                updateSlot();
                hint->Text = L"已還原，自訂圖已備份。";
            }
            catch (Exception^ ex)
            {
                MessageBox::Show(this,ex->Message,L"無法還原",MessageBoxButtons::OK,MessageBoxIcon::Warning);
            }
        }

        void done(Object^, EventArgs^) { Close(); }

    public:
        ArtGallery(array<String^>^ labels)
        {
            names = labels;
            art = gcnew array<Image^>(ActorArt::Count);
            cells = gcnew array<Button^>(ActorArt::Count);
            // 依第一波、第二波、精英排列，最後一格是第三關的燼冠紅龍。
            order = gcnew array<int>{0,1,5,6, 2,3,7,8, 4,9,10,11};
            SuspendLayout();
            Text = L"Orb Rogue  ·  角色換圖";
            AutoScaleMode = System::Windows::Forms::AutoScaleMode::None;
            FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
            StartPosition = FormStartPosition::CenterParent;
            ShowInTaskbar = false;
            MaximizeBox = false;
            MinimizeBox = false;
            DoubleBuffered = true;
            ClientSize = Drawing::Size(910,590);
            ForeColor = Color::White;
            BackColor = Color::FromArgb(12,20,34);
            big = gcnew Drawing::Font(L"Microsoft JhengHei UI",17,FontStyle::Bold);
            bold = gcnew Drawing::Font(L"Microsoft JhengHei UI",10,FontStyle::Bold);
            small = gcnew Drawing::Font(L"Microsoft JhengHei UI",9);
            label(this,L"角色換圖",big,Color::White,22,17,164,42,ContentAlignment::MiddleLeft);
            label(this,L"選擇一個角色，再從電腦挑選圖片。",small,muted(),176,21,440,37,ContentAlignment::MiddleLeft);
            Button^ back = button(this,L"返回遊戲    Esc",738,19,148,37,gcnew EventHandler(this,&ArtGallery::done));
            CancelButton = back;
            for (int n = 0; n < ActorArt::Count; ++n)
            {
                int slot = order[n];
                art[slot] = ActorArt::load(slot);
                Button^ b = button(this,L"",24 + 149*(n%4),78 + 155*(n/4),139,145,
                    gcnew EventHandler(this,&ArtGallery::selectCell));
                b->Tag = slot;
                b->AccessibleName = group(slot) + L" " + names[slot];
                b->Paint += gcnew PaintEventHandler(this,&ArtGallery::paintCell);
                cells[slot] = b;
            }
            Panel^ detail = gcnew Panel();
            detail->SetBounds(628,78,258,455);
            detail->BackColor = panelColor();
            Controls->Add(detail);
            heading = label(detail,L"",big,Color::White,6,8,246,36,ContentAlignment::MiddleCenter);
            filenameLabel = label(detail,L"",small,muted(),4,44,250,23,ContentAlignment::MiddleCenter);
            preview = gcnew PictureBox();
            preview->SetBounds(25,71,208,154);
            preview->SizeMode = PictureBoxSizeMode::Zoom;
            detail->Controls->Add(preview);
            skillTitle = label(detail,L"",bold,Color::White,5,228,248,24,ContentAlignment::MiddleCenter);
            skillNote = label(detail,L"",small,Color::White,5,252,248,46,ContentAlignment::MiddleCenter);
            hint = label(detail,L"",small,muted(),0,300,258,28,ContentAlignment::MiddleCenter);
            Button^ replace = button(detail,L"選擇圖片",20,333,218,43,
                gcnew EventHandler(this,&ArtGallery::chooseImage));
            replace->BackColor = Color::FromArgb(89,218,222);
            replace->ForeColor = BackColor;
            replace->FlatAppearance->MouseOverBackColor = Color::FromArgb(132,237,240);
            replace->FlatAppearance->MouseDownBackColor = Color::FromArgb(64,193,197);
            replace->FlatAppearance->BorderSize = 0;
            reset = button(detail,L"還原預設圖",20,385,218,43,
                gcnew EventHandler(this,&ArtGallery::restoreDefault));
            label(this,L"換圖期間戰鬥暫停。更換或還原時，舊的自訂圖會保存在 Assets\\Backup。",small,muted(),
                22,544,866,32,ContentAlignment::MiddleLeft);
            activate(ActorArt::Player);
            ActiveControl = cells[ActorArt::Player];
            ResumeLayout(false);
        }

    protected:
        ~ArtGallery()
        {
            if (preview != nullptr) preview->Image = nullptr;
            for each (Image^ img in art) if (img != nullptr) delete img;
            delete big;
            delete bold;
            delete small;
        }
    };
}
