#include "../Form1.h"

namespace CppCLRWinFormsProject {

// 在表單直接畫金幣，金額讀取本局餘額。
void Form1::draw_wallet(Graphics^ g)
{
    g->FillEllipse(Brushes::SaddleBrown,Rectangle(196,19,30,31));
    g->FillEllipse(Brushes::Khaki,Rectangle(196,17,30,30));
    g->FillEllipse(Brushes::Goldenrod,Rectangle(198,19,26,26));
    g->FillEllipse(Brushes::DarkGoldenrod,Rectangle(201,22,20,20));
    g->FillEllipse(Brushes::Gold,Rectangle(202,23,18,18));
    Pen^ mint=gcnew Pen(Color::FromArgb(173,94,16),2.5f);
    g->DrawLine(mint,Point(211,26),Point(215,32));
    g->DrawLine(mint,Point(215,32),Point(211,38));
    g->DrawLine(mint,Point(211,38),Point(207,32));
    g->DrawLine(mint,Point(207,32),Point(211,26));
    delete mint;
    g->FillEllipse(Brushes::LightYellow,Rectangle(202,20,6,3));
    draw_text(g,String::Format(L"{0}",game.gold()),headingFont,electric(),233.0f,21.0f);
}

void Form1::draw_range_legend(Graphics^ g)
{
    for(int i=0;i<3;++i)
    {
        int x=29+i*190;
        String^ name=L"普通攻擊範圍";
        Color ink=Color::FromArgb(200,215,232);
        if(i==1) { name=L"持續電圈"; ink=electric(); }
        if(i==2) { name=L"待命黑球範圍"; ink=purple(); }
        Pen^ sample=gcnew Pen(ink,2.0f);
        if(i==0) sample->DashStyle=DashStyle::Dash;
        g->DrawEllipse(sample,Rectangle(x,687,15,15));
        delete sample;
        draw_text(g,name,legendFont,ink,(float)x+23.0f,684.0f);
    }
}

Color Form1::muted()
{
    return Color::FromArgb(150, 169, 192);
}

Color Form1::cyan()
{
    return Color::FromArgb(91, 220, 231);
}

Color Form1::electric()
{
    return Color::FromArgb(251, 215, 111);
}

Color Form1::frost()
{
    return Color::FromArgb(144, 212, 254);
}

Color Form1::purple()
{
    return Color::FromArgb(193, 161, 255);
}

Color Form1::orb_color(int kind)
{
    if (kind == 1) return electric();
    if (kind == 2) return frost();
    if (kind == 3) return purple();
    return Color::FromArgb(77, 101, 129);
}

// 五、Paint：只讀取遊戲資料，負責畫格線、人物、球位、血條和效果。
PointF Form1::screen_point(float x, float y)
{
    return PointF(24 + x * 760.0f / GameSession::ArenaWidth, 224 + y * 456.0f / GameSession::ArenaHeight);
}

void Form1::fill_rectangle(Graphics^ g, Color color, Rectangle bounds)
{
    SolidBrush^ brush = gcnew SolidBrush(color);
    g->FillRectangle(brush, bounds);
    delete brush;
}

void Form1::draw_text(Graphics^ g, String^ text, System::Drawing::Font^ font, Color color, float x, float y)
{
    SolidBrush^ brush = gcnew SolidBrush(color);
    g->DrawString(text, font, brush, PointF(x, y));
    delete brush;
}

void Form1::draw_image_fit(Graphics^ g, Image^ image, RectangleF bounds)
{
    float scale = Math::Min(bounds.Width / image->Width, bounds.Height / image->Height);
    float width = image->Width * scale;
    float height = image->Height * scale;
    g->DrawImage(image, RectangleF(bounds.X + (bounds.Width - width) / 2,
        bounds.Y + (bounds.Height - height) / 2, width, height));
}

void Form1::draw_orb(Graphics^ g, int kind, float x, float y, float radius)
{
    if (kind > 0 && images[kind + 1] != nullptr)
    {
        draw_image_fit(g, images[kind + 1], RectangleF(x - radius, y - radius, radius * 2, radius * 2));
        return;
    }
    SolidBrush^ brush = gcnew SolidBrush(Color::FromArgb(25, 40, 61));
    Pen^ pen = gcnew Pen(orb_color(kind), 2.0f);
    if (kind == 0) pen->DashStyle = DashStyle::Dash;
    // RectangleF 明確指定小數座標，避免 C++/CLI 在 int/float 多載之間無法選擇。
    RectangleF orbBounds(x - radius, y - radius, radius * 2.0f, radius * 2.0f);
    g->FillEllipse(brush, orbBounds);
    g->DrawEllipse(pen, orbBounds);
    if (kind != 0)
    {
        String^ symbol = L"黑";
        if (kind == 1) symbol = L"電";
        if (kind == 2) symbol = L"冰";
        draw_text(g, symbol, smallFont, orb_color(kind), x - 8, y - 9);
    }
    delete pen;
    delete brush;
}

}
