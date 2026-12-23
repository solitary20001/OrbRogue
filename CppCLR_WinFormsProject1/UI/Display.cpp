#include "../Form1.h"

namespace CppCLRWinFormsProject {

// 永遠以設計尺寸計算，避免往返全螢幕時位置累積誤差。
int Form1::px(int value)
{
    return (int)Math::Round(value*(double)viewScale);
}

void Form1::capture_controls(Control^ parentControl)
{
    for each (Control^ item in parentControl->Controls)
    {
        int i=layoutCount++;
        widgets[i]=item;
        originals[i]=item->Bounds;
        baseFonts[i]=item->Font;
        capture_controls(item);
    }
}

void Form1::setup_display()
{
    screenButton=gcnew Button();
    screenButton->SetBounds(896,64,200,24);
    screenButton->Text=L"全螢幕   F11";
    screenButton->FlatStyle=System::Windows::Forms::FlatStyle::Flat;
    screenButton->Font=smallFont;
    screenButton->BackColor=Color::FromArgb(23,52,71);
    screenButton->ForeColor=cyan();
    screenButton->TabStop=false;
    screenButton->Click+=gcnew EventHandler(this,&Form1::switch_screen);
    this->Controls->Add(screenButton);
    int count=this->Controls->Count+statusPanel->Controls->Count+choicePanel->Controls->Count+eventPanel->Controls->Count;
    widgets=gcnew array<Control^>(count);
    originals=gcnew array<Rectangle>(count);
    baseFonts=gcnew array<System::Drawing::Font^>(count+3);
    capture_controls(this);
    baseFonts[count]=bodyFont;
    baseFonts[count+1]=headingFont;
    baseFonts[count+2]=smallFont;
    this->MinimumSize=System::Drawing::Size(640,460);
    Rectangle work=Screen::FromControl(this)->WorkingArea;
    if(this->Width>work.Width || this->Height>work.Height){
        this->Size=System::Drawing::Size(Math::Min(work.Width,this->Width),Math::Min(work.Height,this->Height));
        this->Location=Point(work.Left+(work.Width-this->Width)/2,work.Top+(work.Height-this->Height)/2);
    }
    this->Resize+=gcnew EventHandler(this,&Form1::display_resize);
    display_resize(this,EventArgs::Empty);
}

void Form1::dispose_fonts(array<System::Drawing::Font^>^ fonts)
{
    if(fonts==nullptr) return;
    for each (System::Drawing::Font^ f in fonts) if(f!=nullptr) delete f;
}

void Form1::display_resize(Object^ sender,EventArgs^ e)
{
    if(!runtimeReady || switchingScreen || this->WindowState==FormWindowState::Minimized) return;
    int w=this->ClientSize.Width,h=this->ClientSize.Height;
    if(w<=0 || h<=0) return;
    float scale=Math::Min(w/1120.0f,h/780.0f);
    int x=(int)Math::Round((w-1120*scale)*0.5);
    int y=(int)Math::Round((h-780*scale)*0.5);
    if(scale==viewScale && x==viewX && y==viewY) return;
    this->SuspendLayout();
    array<System::Drawing::Font^>^ oldFonts=screenFonts;
    if(scale!=viewScale){
        screenFonts=gcnew array<System::Drawing::Font^>(baseFonts->Length);
        for(int j=0;j<baseFonts->Length;j++){
            System::Drawing::Font^ f=baseFonts[j];
            screenFonts[j]=gcnew System::Drawing::Font(f->FontFamily,f->SizeInPoints*scale,f->Style,GraphicsUnit::Point);
        }
    }
    viewScale=scale;
    viewX=x; viewY=y;
    for(int i=0;i<layoutCount;i++){
        Control^ item=widgets[i];
        Rectangle r=originals[i];
        int dx=item->Parent==this ? x : 0;
        int dy=item->Parent==this ? y : 0;
        item->SetBounds(dx+px(r.X),dy+px(r.Y),px(r.Width),px(r.Height));
        if(item!=eventPanel && item->Parent!=eventPanel) item->Font=screenFonts[i];
    }
    refresh_game_ui();
    this->ResumeLayout(true);
    if(oldFonts!=screenFonts) dispose_fonts(oldFonts);
    this->Invalidate(true);
}

void Form1::switch_screen(Object^ sender,EventArgs^ e)
{
    if(!runtimeReady || switchingScreen) return;
    switchingScreen=true;
    if(!fullScreen){
        Rectangle display=Screen::FromControl(this)->Bounds;
        wasMaximized=this->WindowState==FormWindowState::Maximized;
        this->WindowState=FormWindowState::Normal;
        savedWindow=this->Bounds;
        this->FormBorderStyle=System::Windows::Forms::FormBorderStyle::None;
        this->Bounds=display;
        screenButton->Text=L"回到視窗   Esc";
    }else{
        this->FormBorderStyle=System::Windows::Forms::FormBorderStyle::Sizable;
        this->Bounds=savedWindow;
        if(wasMaximized) this->WindowState=FormWindowState::Maximized;
        screenButton->Text=L"全螢幕   F11";
    }
    fullScreen=!fullScreen;
    switchingScreen=false;
    display_resize(this,EventArgs::Empty);
}
}
