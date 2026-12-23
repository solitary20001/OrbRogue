#pragma once

// 0 表示空位，1、2、3 分別為電、冰、黑。
class OrbSystem
{
    int slots[4] = {};
    int used = 0;
    int limit = 3;
public:
    int size() const { return used; }
    int capacity() const { return limit; }
    int at(int index) const;
    int count(int kind) const;
    int push(int kind); // 傳回被推出的球，未滿時傳回 0
    bool expand();
};
