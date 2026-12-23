#pragma once

namespace CppCLRWinFormsProject {
    using namespace System;
    using namespace System::Drawing;
    using namespace System::Drawing::Drawing2D;

    // Draw at 224 x 188 logical pixels. All coordinates are local to the event illustration.
    public ref class EventArt abstract sealed
    {
    private:
        static Color rgb(int n)
        {
            return Color::FromArgb((n >> 16) & 255, (n >> 8) & 255, n & 255);
        }
        static void line(Graphics^ g, Color color, float w, int x, int y, int u, int v)
        {
            Pen pen(color, w);
            pen.StartCap = LineCap::Round;
            pen.EndCap = LineCap::Round;
            g->DrawLine(%pen, x, y, u, v);
        }
        static void disc(Graphics^ g, Color color, int x, int y, int r)
        {
            SolidBrush brush(color);
            g->FillEllipse(%brush, x-r, y-r, r*2, r*2);
        }
        static void ring(Graphics^ g, Color color, float w, int x, int y, int r)
        {
            Pen pen(color, w);
            g->DrawEllipse(%pen, x-r, y-r, r*2, r*2);
        }
        static void glow(Graphics^ g, Color color, int x, int y, int r)
        {
            for (int i=10; i>=1; --i) disc(g, Color::FromArgb(7+2*(10-i),color), x,y,r*i/10);
        }
        static void face(Graphics^ g, int a, int b, cli::array<int>^ xy)
        {
            cli::array<Point>^ pts = gcnew cli::array<Point>(xy->Length/2);
            int top = xy[1], bottom = xy[1];
            for (int i=0; i<pts->Length; ++i)
            {
                int y = xy[2*i+1];
                pts[i] = Point(xy[2*i],y);
                if (top > y) top = y;
                if (bottom < y) bottom = y;
            }
            LinearGradientBrush fill(Point(0,top-1), Point(0,bottom+1), rgb(a), rgb(b));
            g->FillPolygon(%fill,pts);
        }
        static void glint(Graphics^ g, int x, int y, int r, int ink)
        {
            glow(g,rgb(ink),x,y,2*r);
            face(g,ink,ink,gcnew cli::array<int>{x,y-r, x+1,y-1, x+r*2/3,y, x+1,y+1, x,y+r, x-1,y+1, x-r*2/3,y, x-1,y-1});
            disc(g,Color::White,x,y,1);
        }
        static void seal(Graphics^ g, Color accent)
        {
            glow(g,accent,112,94,86);
            ring(g,Color::FromArgb(104,accent),1.2f,112,94,80);
            ring(g,Color::FromArgb(56,accent),1.0f,112,94,68);
            for (int i=0; i<48; ++i)
            {
                double a = i * Math::PI/24.0;
                double c = Math::Cos(a), s = Math::Sin(a);
                int d = i%6==0 ? 70 : 75;
                line(g,Color::FromArgb(i%6==0?170:85,accent),1,
                    112+(int)Math::Round(d*c),94+(int)Math::Round(d*s),
                    112+(int)Math::Round(79*c),94+(int)Math::Round(79*s));
                if(i%6==0) disc(g,accent,112+(int)Math::Round(80*c),94+(int)Math::Round(80*s),2);
            }
            glint(g,35,58,5,0xb8ddff);
            glint(g,194,115,4,0xd8f7ff);
            disc(g,accent,196,70,1);
            disc(g,accent,51,152,1);
            disc(g,accent,28,117,2);
        }

        static void altar(Graphics^ g)
        {
            // Floating crystal and a tiered obsidian plinth.
            face(g,0x6d6ea4,0x242040,gcnew cli::array<int>{58,133,68,123,156,123,166,133,166,142,58,142});
            face(g,0xceb6ff,0x685795,gcnew cli::array<int>{58,133,68,123,156,123,166,133});
            face(g,0x4c417a,0x211d39,gcnew cli::array<int>{69,128,76,116,148,116,155,128});
            face(g,0x8379c0,0x3c336e,gcnew cli::array<int>{74,94,150,94,145,123,79,123});
            face(g,0x433067,0x19162d,gcnew cli::array<int>{84,96,140,96,136,123,88,123});
            face(g,0xfce3ff,0xaa82ec,gcnew cli::array<int>{65,97,77,87,147,87,159,97});
            face(g,0x9d70cf,0x664193,gcnew cli::array<int>{65,97,159,97,153,105,71,105});
            face(g,0xf9ce78,0xc48644,gcnew cli::array<int>{99,103,125,103,112,121});
            face(g,0xf596ff,0x8253e4,gcnew cli::array<int>{105,105,119,105,112,115});
            line(g,rgb(0xfae4a5),2,65,134,159,134);
            line(g,rgb(0xbd7def),2,84,110,84,119);
            line(g,rgb(0xbd7def),2,140,110,140,119);
            line(g,rgb(0x75549e),4,85,94,139,94);
            line(g,rgb(0xeabaff),2,94,94,130,94);
            glow(g,rgb(0xc575ff),112,61,44);
            face(g,0xeae2ff,0x8533e1,gcnew cli::array<int>{112,26,137,56,112,89,87,56});
            face(g,0xffffff,0xd581ff,gcnew cli::array<int>{112,26,103,58,87,56});
            face(g,0xf3baff,0x8554e6,gcnew cli::array<int>{112,26,123,58,103,58});
            face(g,0xc4a1ff,0x7842bf,gcnew cli::array<int>{112,26,137,56,123,58});
            face(g,0xd695ff,0x7938b1,gcnew cli::array<int>{87,56,103,58,112,89});
            face(g,0xe7d8ff,0x9f65ff,gcnew cli::array<int>{103,58,123,58,112,89});
            face(g,0x9f65fa,0x561f98,gcnew cli::array<int>{123,58,137,56,112,89});
            line(g,rgb(0xfffaff),2,112,26,87,56);
            glint(g,102,58,9,0xffffff);
            glint(g,145,41,5,0xf6c3ff);
            glint(g,72,75,7,0xd8aaff);
        }

        static void core(Graphics^ g)
        {
            // Ten radial teeth, inset rivets, a broken casing and a hot split.
            for (int i=0; i<10; ++i)
            {
                GraphicsState^ state = g->Save();
                g->TranslateTransform(112.0f,94.0f);
                g->RotateTransform(36.0f*i+8);
                face(g,0xa3aec6,0x455170,gcnew cli::array<int>{-9,-46,-7,-61,7,-61,9,-46});
                line(g,rgb(0xd9ddeb),2,-6,-60,5,-60);
                g->Restore(state);
            }
            disc(g,rgb(0x232338),112,94,51);
            ring(g,rgb(0x818cab),7,112,94,48);
            ring(g,rgb(0xe8ac5a),3,112,94,42);
            for (int i=0;i<8;++i)
            {
                double a = Math::PI*i/4;
                int x=112+(int)Math::Round(48*Math::Cos(a)), y=94+(int)Math::Round(48*Math::Sin(a));
                disc(g,rgb(0x31324a),x,y,3);
                disc(g,rgb(0xced5e9),x,y-1,1);
            }
            glow(g,rgb(0xff591f),112,94,41);
            face(g,0xffa52c,0xcb3418,gcnew cli::array<int>{112,58,143,76,143,112,112,130,81,112,81,76});
            face(g,0xfff1a0,0xff921c,gcnew cli::array<int>{112,58,112,95,81,76});
            face(g,0xfff691,0xf24c26,gcnew cli::array<int>{112,58,143,76,112,95});
            face(g,0xff7524,0xaf292c,gcnew cli::array<int>{81,76,112,95,112,130,81,112});
            face(g,0xf46b1a,0xf7a71c,gcnew cli::array<int>{112,95,143,76,143,112,112,130});
            face(g,0x3b2837,0x222135,gcnew cli::array<int>{132,42,121,71,128,78,110,95,120,102,94,139,102,108,95,103,114,82,108,76});
            face(g,0xfffca2,0xfffa9b,gcnew cli::array<int>{132,42,116,75,123,79,104,99,112,104,94,139,107,105,99,102,117,80,111,75});
            glint(g,112,92,11,0xfff999);
            glint(g,58,54,6,0xffad46);
            glint(g,172,111,6,0xff9137);
        }

        static void coin(Graphics^ g, int x, int y)
        {
            disc(g,rgb(0x8d4828),x,y+2,10);
            disc(g,rgb(0xffcf55),x,y,10);
            ring(g,rgb(0xb96c26),1.5f,x,y,7);
            line(g,rgb(0xfff9b2),3,x,y-3,x,y+3);
        }
        static void merchant(Graphics^ g)
        {
            // Brass-framed travelling stall, striped silk and wares.
            face(g,0x352f40,0x172332,gcnew cli::array<int>{66,70,158,70,158,132,66,132});
            line(g,rgb(0xb17441),6,68,77,68,122);
            line(g,rgb(0xb17441),6,156,77,156,122);
            line(g,rgb(0xffe29b),2,66,78,66,120);
            line(g,rgb(0xffe29b),2,154,78,154,120);
            face(g,0xe6a659,0x875032,gcnew cli::array<int>{60,115,164,115,157,144,67,144});
            face(g,0x213340,0x18363d,gcnew cli::array<int>{67,121,157,121,153,139,71,139});
            line(g,rgb(0xffe09a),3,60,116,164,116);
            face(g,0xf9c264,0xae713f,gcnew cli::array<int>{97,117,127,117,123,144,112,149,101,144});
            face(g,0x77efe0,0x12777d,gcnew cli::array<int>{101,118,123,118,120,141,112,145,104,141});
            glint(g,112,131,8,0xffefa5);
            for(int i=0; i<5; i++)
            {
                int a=72+16*i, b=52+24*i;
                int hi=(i%2==0)?0x74fce0:0xfff7db;
                int lo=(i%2==0)?0x1dae9f:0xface87;
                face(g,hi,lo,gcnew cli::array<int>{a,46,a+16,46,b+24,74,b,74});
                face(g,lo,(i%2==0)?0x136366:0xb6753c,gcnew cli::array<int>{b,74,b+24,74,b+24,81,b+20,86,b+12,89,b+4,86,b,81});
            }
            line(g,rgb(0xffe1a4),3,71,46,153,46);
            line(g,rgb(0xfff7ce),2,53,74,171,74);
            face(g,0xffc368,0xbe7637,gcnew cli::array<int>{112,26,123,37,112,51,101,37});
            face(g,0xd9fff4,0x34ae99,gcnew cli::array<int>{112,31,118,37,112,46,106,37});
            face(g,0xd6faff,0x269eb3,gcnew cli::array<int>{83,94,92,94,92,98,99,106,96,115,79,115,76,106,83,98});
            line(g,rgb(0xffc661),4,82,94,93,94);
            glint(g,84,105,5,0xd7fff8);
            coin(g,119,104);
            coin(g,137,105);
            glint(g,134,98,6,0xffffbb);
            glint(g,165,52,5,0x7bffe3);
        }

        static void chest(Graphics^ g)
        {
            // Open coffer, gold lining and an emerald clasp.
            face(g,0xffea9c,0xcd7a30,gcnew cli::array<int>{58,84,58,57,68,44,156,44,166,57,166,84});
            face(g,0x68352d,0x2c1f2e,gcnew cli::array<int>{64,80,64,59,71,50,153,50,160,59,160,80});
            face(g,0x994637,0x502733,gcnew cli::array<int>{73,75,73,56,151,56,151,75});
            line(g,rgb(0xefa858),3,75,59,75,73);
            line(g,rgb(0xefa858),3,149,59,149,73);
            face(g,0xffdf6f,0xf49333,gcnew cli::array<int>{60,79,164,79,172,98,52,98});
            glow(g,rgb(0xffbf37),112,86,46);
            coin(g,81,88);
            coin(g,98,85);
            coin(g,144,88);
            face(g,0xd9fffb,0x239f9e,gcnew cli::array<int>{112,81,119,71,133,71,140,81,126,98});
            face(g,0xffffff,0x60ffdc,gcnew cli::array<int>{119,71,130,71,126,98});
            face(g,0xc5602c,0x643136,gcnew cli::array<int>{54,94,170,94,164,140,60,140});
            line(g,rgb(0xffdf6e),5,54,96,170,96);
            line(g,rgb(0xf3aa45),5,62,139,162,139);
            line(g,rgb(0x753627),3,60,117,164,117);
            face(g,0xffe790,0xde821d,gcnew cli::array<int>{62,98,77,98,80,137,67,137});
            face(g,0xffe790,0xde821d,gcnew cli::array<int>{147,98,162,98,157,137,144,137});
            face(g,0xffdb79,0xb55c20,gcnew cli::array<int>{95,95,129,95,129,115,112,128,95,115});
            face(g,0x204653,0x0c2437,gcnew cli::array<int>{100,99,124,99,124,113,112,122,100,113});
            face(g,0xc2ffdf,0x11b89a,gcnew cli::array<int>{112,100,121,109,112,119,103,109});
            glint(g,104,65,9,0xfff6b6);
            glint(g,158,94,8,0xffffce);
            glint(g,63,50,6,0xfff6b6);
        }

        static void workshop(Graphics^ g)
        {
            // Hammer with a split steel anvil and embers.
            line(g,rgb(0x603849),13,69,52,144,31);
            line(g,rgb(0xce8f56),8,69,51,144,30);
            line(g,rgb(0xffe3a1),2,69,48,144,27);
            face(g,0xa1d3ee,0x46547e,gcnew cli::array<int>{67,38,95,30,109,71,81,80});
            face(g,0xebfbff,0x6999cc,gcnew cli::array<int>{62,36,96,25,101,36,66,47});
            face(g,0xecfdff,0x688bbb,gcnew cli::array<int>{72,72,108,61,113,76,77,86});
            face(g,0x81c5e0,0x327897,gcnew cli::array<int>{81,45,93,42,98,58,86,62});
            line(g,rgb(0xd5feff),2,84,46,89,59);
            face(g,0x8baac8,0x343b63,gcnew cli::array<int>{75,95,153,95,142,113,130,118,128,128,143,139,82,139,94,128,92,116,79,111});
            face(g,0x879dcc,0x485576,gcnew cli::array<int>{82,99,100,99,106,121,99,135,90,135,98,126,96,113});
            face(g,0x839cce,0x405680,gcnew cli::array<int>{49,91,172,91,170,102,148,108,84,108,65,103});
            face(g,0xd5faff,0x7cafdc,gcnew cli::array<int>{49,91,172,91,170,97,67,97});
            face(g,0x8fb5df,0x485f81,gcnew cli::array<int>{82,134,143,134,154,145,71,145});
            line(g,rgb(0xcbeaff),2,82,134,142,134);
            face(g,0x213446,0x222139,gcnew cli::array<int>{134,91,119,101,124,110,109,125,116,109,111,100});
            line(g,rgb(0xeba362),1.5f,133,91,115,100);
            line(g,rgb(0xeba362),1.5f,115,100,120,109);
            glow(g,rgb(0xff9a3e),103,88,21);
            line(g,rgb(0xffc263),3,119,79,133,68);
            line(g,rgb(0xfff6bc),2,130,83,150,79);
            line(g,rgb(0xffb246),2,116,67,120,54);
            glint(g,102,88,10,0xfff7b3);
            glint(g,151,61,6,0xffc353);
            glint(g,65,118,5,0xa3e5ff);
        }
        static void crystalGarden(Graphics^ g, bool grown)
        {
            line(g,rgb(0x83dcc6),6,112,145,112,79);
            face(g,0xb8ffe8,0x248693,gcnew cli::array<int>{112,123,73,111,60,85,94,94});
            face(g,0xb8ffe8,0x248693,gcnew cli::array<int>{112,112,122,85,158,74,147,99});
            face(g,0xe5ffff,0x297aca,gcnew cli::array<int>{112,37,135,67,112,99,89,67});
            line(g,Color::White,2,112,42,112,86);
            if(grown) {glint(g,71,77,16,0xffcc4c);glint(g,151,66,17,0xd4aaff);}
        }

        static void brokenBridge(Graphics^ g, Color accent)
        {
            for(int i=0;i<5;i++)
                line(g,rgb(0xba8252),10,49+28*i,85,49+28*i,106);
            line(g,accent,3,45,78,83,84);
            line(g,accent,3,83,84,97,123);
            line(g,accent,3,171,78,129,84);
            disc(g,rgb(0x102035),112,95,24);
            line(g,accent,6,112,72,112,98);
            disc(g,accent,112,110,4);
        }

        static void dynamo(Graphics^ g, Color accent)
        {
            ring(g,accent,4,112,94,53);
            face(g,0xffffcc,0xffac31,gcnew cli::array<int>{121,39,76,103,108,101,96,151,149,79,120,83});
            glint(g,139,63,11,0xffda65);
        }

        static void moonwell(Graphics^ g, Color accent)
        {
            disc(g,accent,106,78,42);
            disc(g,rgb(0x13263c),123,65,38);
            glint(g,139,87,13,0xdabaff);
            for(int j=0;j<3;j++)
                line(g,accent,3,62+10*j,130+j*8,161-10*j,130+j*8);
        }

        static void beacon(Graphics^ g, Color accent)
        {
            face(g,0xb1faf9,0x347c93,gcnew cli::array<int>{100,73,124,73,139,147,85,147});
            line(g,accent,6,88,75,136,75);
            glint(g,112,55,26,0xffedba);
        }

        static void libraryBook(Graphics^ g)
        {
            face(g,0xffedcc,0xa283bd,gcnew cli::array<int>{51,55,110,74,110,144,51,125});
            face(g,0xffedcc,0xa283bd,gcnew cli::array<int>{173,55,114,74,114,144,173,125});
            for(int j=0;j<4;++j) {
                line(g,rgb(0x684974),3,65,75+j*11,97,85+j*11);
                line(g,rgb(0x684974),3,128,85+j*11,159,75+j*11);
            }
            glint(g,112,52,15,0xffecbb);
        }

        static void haven(Graphics^ g, Color accent)
        {
            disc(g,accent,112,74,32);
            face(g,0x7fd7ba,0x235477,gcnew cli::array<int>{38,137,84,63,134,137});
            face(g,0x99edd3,0x213e64,gcnew cli::array<int>{84,137,139,71,185,137});
            line(g,accent,3,55,140,173,140);
        }
    public:
        static void Draw(Graphics^ g, int kind, Color accent)
        {
            GraphicsState^ state = g->Save();
            try
            {
                g->SmoothingMode = SmoothingMode::AntiAlias;
                seal(g,accent);
                switch (kind)
                {
                case 1: altar(g); break;
                case 2: core(g); break;
                case 3: merchant(g); break;
                case 4: chest(g); break;
                case 5: workshop(g); break;
                case 6: case 10: crystalGarden(g, kind==10); break;
                case 7: brokenBridge(g, accent); break;
                case 8: dynamo(g, accent); break;
                case 9: moonwell(g, accent); break;
                case 11: merchant(g); glint(g,146,57,16,0xffdf80); break;
                case 12: beacon(g, accent); break;
                case 13: libraryBook(g); break;
                case 14: haven(g, accent); break;
                }
            }
            finally { g->Restore(state); }
        }
    };
}

