#pragma once
#include "../data_format.h"
#include "OrbSystem.h"

class Player
{
    float hp;
    bool demo = false;
    float shield = 0;
    int coins = 0;
public:
    bool demo_enabled() const { return demo; }
    void set_demo(bool enabled);
    position pos = {};
    vw vel = {};
    OrbSystem orbs;
    explicit Player(float health = 120);
    float health() const { return hp; }
    float armor() const { return shield; }
    int gold() const { return coins; }
    void set_health(float value);
    void set_armor(float value);
    void set_gold(int value);
    void add_armor(float amount);
    void earn(int amount);
    bool pay(int cost);
    bool spend_health(float amount);
    void heal(float amount, float maximum);
    float take_damage(float amount);
    bool move_toward(float x, float y, float speed, float dt);
};
