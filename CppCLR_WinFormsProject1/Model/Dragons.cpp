#include "../GameSession.h"

void Boss::move(GameSession& game, int i, float dt)
{
    if (game.breathLeft > 0 || game.followLeft > 0) return;
    float d = game.enemy_distance(i);
    float dx = d > 0.01f ? (game.player.pos.X - pos.X) / d : 1.0f;
    float dy = d > 0.01f ? (game.player.pos.Y - pos.Y) / d : 0.0f;
    fly(game, dt, d, dx, dy);
}

void Boss::steer(float dt, float dx, float dy, float toward, float side)
{
    pos.X += (dx * toward - dy * side) * dt;
    pos.Y += (dy * toward + dx * side) * dt;
}

// 紅龍留出側移空間，玩家靠牆時再多退一步。靠近場邊時往場內繞。
void EmberDragon::fly(const GameSession& game, float dt, float d, float dx, float dy)
{
    float x=game.player.pos.X, y=game.player.pos.Y;
    bool edge=x<130 || x>game.ArenaWidth-130 || y<130 || y>game.ArenaHeight-130;
    float target=edge?174.0f:145.0f;
    float toward=std::fmax(-98.0f,std::fmin(112.0f,(d-target)*2.0f));
    float side=shotsFired%4<2?46.0f:-46.0f;
    if(pos.X<120 || pos.X>880 || pos.Y<120 || pos.Y>480){
        float inward=(pos.X-500)*dy+(300-pos.Y)*dx;
        side=inward>=0?62.0f:-62.0f;
    }
    steer(dt,dx,dy,toward,side);
}

// 白龍維持射距，每次射擊後變換方向。
void GlacierDragon::fly(const GameSession&, float dt, float d, float dx, float dy)
{
    float toward = std::fmax(-48.0f, std::fmin(62.0f, (d - 145) * 2));
    steer(dt, dx, dy, toward, shotsFired % 2 ? 42.0f : -42.0f);
}

// 影龍沿射程內緣繞行，直接旋轉相對位置，避免逐幀向外漂移。
void EclipseDragon::fly(const GameSession& game, float dt, float d, float dx, float dy)
{
    float orbit = std::fmin(115.0f, std::fmax(0.0f, game.common_range() - 4.0f));
    float toward = std::fmax(-65.0f, std::fmin(94.0f, (d - orbit) * 2));
    float side = (game.marks == 2 ? 155.0f : 76.0f)
        * (game.breathsCast & 1 ? -1 : 1);
    if (d <= 1.0f) { steer(dt, dx, dy, toward, side); return; }
    float angle = side * dt / d;
    float c = std::cos(angle), s = std::sin(angle);
    float radius = d - toward * dt;
    pos.X = game.player.pos.X - radius * (dx * c - dy * s);
    pos.Y = game.player.pos.Y - radius * (dy * c + dx * s);
}
