#pragma once

namespace CppCLRWinFormsProject {
    using namespace System;
    using namespace System::Drawing;
    using namespace System::IO;
    using namespace System::Windows::Forms;

    // 這裡只管理圖檔。角色編號與戰場上隨機生成的位置無關。
    public ref class ActorArt abstract sealed
    {
    public:
        literal int Player = 0;
        literal int Boss = 11;
        literal int Count = 12;

        static int enemySlot(int kind) { return kind + 1; }

        static String^ filename(int slot)
        {
            if (slot == Player) return L"player.png";
            if (slot == Boss) return L"boss.png";
            if (slot < 1 || slot >= Boss) throw gcnew ArgumentOutOfRangeException(L"slot");
            return String::Format(L"enemy-{0}.png", slot - 1);
        }

        static String^ folder() { return Path::Combine(Application::StartupPath, L"Assets"); }
        static String^ path(int slot) { return Path::Combine(folder(), filename(slot)); }

        // 解碼完就關檔，遊戲執行中也能換圖。損毀或缺少自訂檔時讀取預設圖。
        static Bitmap^ read(String^ file)
        {
            if (!File::Exists(file)) return nullptr;
            Image^ source = nullptr;
            try
            {
                source = Image::FromFile(file);
                if (source->RawFormat->Guid != Imaging::ImageFormat::Png->Guid) return nullptr;
                return gcnew Bitmap(source);
            }
            catch (Exception^) { return nullptr; }
            finally { if (source != nullptr) delete source; }
        }

        static Bitmap^ load(int slot)
        {
            Bitmap^ custom = read(path(slot));
            if (custom != nullptr) return custom;
            return read(Path::Combine(Path::Combine(folder(), L"Defaults"), filename(slot)));
        }

        static String^ backup(int slot)
        {
            String^ dir = Path::Combine(folder(), L"Backup");
            Directory::CreateDirectory(dir);
            return Path::Combine(dir, DateTime::Now.ToString(L"yyyyMMdd-HHmmss-fff") +
                L"-" + Guid::NewGuid().ToString(L"N")->Substring(0, 8) + L"-" + filename(slot));
        }

        static void install(int slot, String^ input)
        {
            String^ dst = path(slot);
            Directory::CreateDirectory(folder());
            String^ temp = Path::Combine(folder(), Guid::NewGuid().ToString(L"N") + L".tmp");
            try
            {
                // 在同一目錄驗證後才替換，避免選錯格式或複製中斷破壞原來的圖。
                File::Copy(input, temp);
                File::SetAttributes(temp, FileAttributes::Normal);
                Bitmap^ test = read(temp);
                if (test == nullptr) throw gcnew InvalidDataException(L"圖片無法讀取，請選擇有效的 PNG 檔。");
                delete test;
                if (File::Exists(dst)) File::Replace(temp, dst, backup(slot));
                else File::Move(temp, dst);
            }
            finally { if (File::Exists(temp)) File::Delete(temp); }
        }

        static void restore(int slot)
        {
            String^ dst = path(slot);
            if (File::Exists(dst)) File::Move(dst, backup(slot));
        }
    };
}
