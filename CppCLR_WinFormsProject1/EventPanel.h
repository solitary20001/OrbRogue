#pragma once
#include "EventArt.h"

namespace CppCLRWinFormsProject {
    using namespace System;
    using namespace System::Drawing;
    using namespace System::Windows::Forms;

    // 仍是原生 WinForms 按鈕，支援滑鼠、Tab、Enter 及停用狀態。
    public ref class EventOption sealed : public Button
    {
        bool over;
    public:
        int number;
        String^ detail;
        Color accent;
        System::Drawing::Font^ heading;

        EventOption(int index, System::Drawing::Font^ title)
        {
            number=index+1;
            heading=title;
            TabIndex=index;
            Name=String::Format(L"eventOption{0}",number);
            FlatStyle=System::Windows::Forms::FlatStyle::Flat;
            UseVisualStyleBackColor=false;
            BackColor=Color::FromArgb(26,44,65);
            DoubleBuffered=true;
            Cursor=Cursors::Hand;
            detail=String::Empty;
            SetBounds(319,165+index*88,635,index==2 ? 70 : 78);
        }

        void present(String^ title, String^ line, Color theme, bool available)
        {
            Text=title;
            detail=line;
            accent=theme;
            Enabled=available;
            AccessibleName=String::Format(L"{0}  {1}",number,title);
            AccessibleDescription=line;
            Invalidate();
        }
    protected:
        virtual void OnMouseEnter(EventArgs^ e) override
        {
            Button::OnMouseEnter(e);
            over=true;
            Invalidate();
        }
        virtual void OnMouseLeave(EventArgs^ e) override
        {
            Button::OnMouseLeave(e);
            over=false;
            Invalidate();
        }
        virtual void OnPaint(PaintEventArgs^ e) override
        {
            int w=635, h=number==3?70:78;
            if(Width==w && Height==h){ render_event(e->Graphics,w,h); return; }
            Bitmap^ surface=gcnew Bitmap(w,h);
            Graphics^ canvas=Graphics::FromImage(surface);
            canvas->Clear(BackColor);
            render_event(canvas,w,h);
            delete canvas;
            e->Graphics->DrawImage(surface,ClientRectangle);
            delete surface;
        }
        void render_event(Graphics^ g,int w,int h)
        {
            bool hot=Enabled && (over || Focused);
            Color ink=Enabled ? accent : Color::FromArgb(139,155,171);
            g->Clear(Enabled ? BackColor : Color::FromArgb(23,34,48));
            SolidBrush tint(Color::FromArgb(hot ? 32 : 8,ink));
            g->FillRectangle(%tint,Rectangle(0,0,w,h));
            Pen frame(Color::FromArgb(hot ? 255 : 100,ink),hot?2.0f:1.0f);
            g->DrawRectangle(%frame,1,1,w-3,h-3);
            SolidBrush tag(ink);
            int y=(h-32)/2;
            g->FillRectangle(%tag,17,y,32,32);
            TextRenderer::DrawText(g,number.ToString(),heading,Rectangle(17,y,32,32),Color::FromArgb(12,24,38),
                TextFormatFlags::HorizontalCenter | TextFormatFlags::VerticalCenter | TextFormatFlags::SingleLine);
            TextRenderer::DrawText(g,Text,heading,Rectangle(62,y-7,560,24),Enabled ? Color::White : ink,
                TextFormatFlags::NoPadding | TextFormatFlags::SingleLine | TextFormatFlags::VerticalCenter);
            TextRenderer::DrawText(g,detail,Font,Rectangle(62,y+19,560,22),Enabled ? Color::FromArgb(198,217,237) : ink,
                TextFormatFlags::NoPadding | TextFormatFlags::SingleLine | TextFormatFlags::VerticalCenter | TextFormatFlags::EndEllipsis);
        }
    };

    // 顯示事件時一次填入字串與圖示編號，重繪視窗不會重新抽獎。
    public ref class EventPanel sealed : public Panel
    {
        System::Drawing::Font^ title;
        System::Drawing::Font^ heading;
        void centered(Graphics^ g, String^ line, System::Drawing::Font^ f, Color ink, int y)
        {
            TextRenderer::DrawText(g,line,f,Rectangle(6,y,278,38),ink,
                TextFormatFlags::VerticalCenter | TextFormatFlags::HorizontalCenter | TextFormatFlags::SingleLine);
        }
    public:
        cli::array<EventOption^>^ options;
        System::Drawing::Image^ rewardIcon;
        int kind;
        Color accent;
        String ^stageText, ^eventName, ^story1, ^story2, ^stats, ^subject, ^explanation;

        EventPanel(System::Drawing::Font^ big, System::Drawing::Font^ h, System::Drawing::Font^ body)
        {
            title=big;
            heading=h;
            Font=body;
            Name=L"eventPanel";
            DoubleBuffered=true;
            Visible=false;
            BackColor=Color::FromArgb(18,32,51);
            options=gcnew cli::array<EventOption^>(3);
            for(int i=0;i<3;++i)
            {
                options[i]=gcnew EventOption(i,h);
                Controls->Add(options[i]);
            }
        }
    protected:
        virtual void OnPaint(PaintEventArgs^ e) override
        {
            Panel::OnPaint(e);
            int w=984, h=440;
            if(Width==w && Height==h){ render_event(e->Graphics,w,h); return; }
            Bitmap^ surface=gcnew Bitmap(w,h);
            Graphics^ canvas=Graphics::FromImage(surface);
            canvas->Clear(BackColor);
            render_event(canvas,w,h);
            delete canvas;
            e->Graphics->DrawImage(surface,ClientRectangle);
            delete surface;
        }
        void render_event(Graphics^ g,int w,int h)
        {
            Color muted=Color::FromArgb(177,198,220);
            SolidBrush side(Color::FromArgb(13,25,42));
            g->FillRectangle(%side,0,0,290,h);
            SolidBrush glow(Color::FromArgb(8,accent));
            g->FillRectangle(%glow,0,0,290,h);
            Pen line(Color::FromArgb(110,accent));
            g->DrawRectangle(%line,0,0,w-1,h-1);
            g->DrawLine(%line,290,0,290,h);
            g->DrawLine(%line,319,59,952,59);
            centered(g,stageText,Font,accent,15);
            System::Drawing::Drawing2D::GraphicsState^ saved=g->Save();
            g->TranslateTransform(33.0f,63.0f);
            EventArt::Draw(g,kind,accent);
            g->Restore(saved);
            centered(g,eventName,title,Color::White,265);
            centered(g,story1,Font,muted,320);
            centered(g,story2,Font,muted,345);
            SolidBrush accentBrush(accent);
            g->FillRectangle(%accentBrush,124,398,42,2);
            TextRenderer::DrawText(g,stats,Font,Rectangle(318,17,640,30),muted,
                TextFormatFlags::VerticalCenter | TextFormatFlags::SingleLine);
            if(rewardIcon!=nullptr) g->DrawImage(rewardIcon,Rectangle(318,60,38,38));
            int indent=rewardIcon!=nullptr?44:0;
            TextRenderer::DrawText(g,subject,heading,Rectangle(318+indent,70,640-indent,27),accent,TextFormatFlags::SingleLine);
            TextRenderer::DrawText(g,explanation,Font,Rectangle(318,103,640,55),Color::FromArgb(208,222,237),
                TextFormatFlags::WordBreak | TextFormatFlags::EndEllipsis);
        }
    };
}

