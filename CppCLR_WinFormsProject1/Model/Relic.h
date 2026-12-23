#pragma once
class Relic
{
    int id;
public:
    static const int Count = 18;
    explicit Relic(int number) : id(number) {}
    int tier() const;
};
