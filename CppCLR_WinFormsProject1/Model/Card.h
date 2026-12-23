#pragma once
class Card
{
    int id;
public:
    static const int Count = 24;
    explicit Card(int number) : id(number) {}
    bool unique() const { return id == 7 || id == 10 || id == 18; }
    int orb_count() const;
    int orb_at(int index) const;
};
