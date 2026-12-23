#include "Player.h"
#include <cmath>

Player::Player(float health)
{
    set_health(health);
}

void Player::set_demo(bool enabled)
{
    demo = enabled;
    if (demo && hp > 0 && hp < 1) hp = 1;
}

void Player::set_health(float value)
{
    float floorHP = demo ? 1.0f : 0.0f;
    hp = value > floorHP ? value : floorHP;
}
void Player::set_armor(float value) { shield = value > 0 ? value : 0; }
void Player::set_gold(int value) { coins = value > 0 ? value : 0; }

void Player::add_armor(float amount)
{
    if (amount > 0) shield += amount;
}

void Player::earn(int amount)
{
    if (amount > 0) coins += amount;
}

bool Player::pay(int cost)
{
    if (cost < 0 || cost > coins) return false;
    coins -= cost;
    return true;
}

// 事件支付生命不經過護甲，也不能讓角色死亡。
bool Player::spend_health(float amount)
{
    if (amount < 0 || amount >= hp) return false;
    set_health(hp - amount);
    return true;
}

void Player::heal(float amount, float maximum)
{
    if (amount > 0 && hp < maximum)
        hp = hp + amount < maximum ? hp + amount : maximum;
}

// 回傳本次護甲吸收量，讓戰鬥系統處理破甲時觸發的遺物。
float Player::take_damage(float amount)
{
    if (amount <= 0) return 0;
    float blocked = shield < amount ? shield : amount;
    shield -= blocked;
    set_health(hp - (amount - blocked));
    return blocked;
}

bool Player::move_toward(float x, float y, float speed, float dt)
{
    vel.V = 0;
    if (speed <= 0 || dt <= 0) return false;
    float dx = x - pos.X, dy = y - pos.Y;
    float length = std::sqrt(dx * dx + dy * dy);
    float step = speed * dt;
    if (length > 0.001f) pos.Theta = std::atan2(dy, dx);
    if (length <= step || length < 0.001f)
    {
        pos.X = x;
        pos.Y = y;
        return true;
    }
    vel.V = step / dt;
    pos.X += dx * step / length;
    pos.Y += dy * step / length;
    return false;
}
