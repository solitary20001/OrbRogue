#include "../GameSession.h"

void EnemyTeam::reset(int bossId)
{
    dragonId = bossId;
    ember = EmberDragon();
    glacier = GlacierDragon();
    eclipse = EclipseDragon();
    elite = EliteEnemy();
    for (int i = 0; i < 5; ++i) regular[i] = Enemy();
}

Enemy& EnemyTeam::operator[](int i)
{
    if (i == 0 && dragonId == GameSession::Ember) return ember;
    if (i == 0 && dragonId == GameSession::Glacier) return glacier;
    if (i == 0 && dragonId == GameSession::Eclipse) return eclipse;
    if (i == 4 && dragonId < 0) return elite;
    return regular[i];
}

const Enemy& EnemyTeam::operator[](int i) const
{
    if (i == 0 && dragonId == GameSession::Ember) return ember;
    if (i == 0 && dragonId == GameSession::Glacier) return glacier;
    if (i == 0 && dragonId == GameSession::Eclipse) return eclipse;
    if (i == 4 && dragonId < 0) return elite;
    return regular[i];
}

void Enemy::move(GameSession& game, int i, float dt)
{
    float limit = std::fmax(0.0f, game.enemy_speed(i));
    wanderTime -= dt;
    if (wanderTime <= 0)
    {
        float angle = game.random_unit() * 6.28318530718f;
        V.Vx = std::cos(angle) * limit;
        V.Vy = std::sin(angle) * limit;
        wanderTime = 0.7f + game.random_unit() * 1.2f;
    }
    float length = std::sqrt(V.Vx * V.Vx + V.Vy * V.Vy);
    if (length > limit && length > 0)
    {
        V.Vx *= limit / length;
        V.Vy *= limit / length;
    }
    float x = pos.X + V.Vx * dt;
    float y = pos.Y + V.Vy * dt;
    const float right = GameSession::ArenaWidth - 24.0f;
    const float bottom = GameSession::ArenaHeight - 24.0f;
    if (x < 24 || x > right) V.Vx = -V.Vx;
    if (y < 24 || y > bottom) V.Vy = -V.Vy;
    pos.X = std::fmax(24.0f, std::fmin(x, right));
    pos.Y = std::fmax(24.0f, std::fmin(y, bottom));
}

void EliteEnemy::move(GameSession& game, int i, float dt)
{
    if ((game.zoneLeft > 0 || (game.zoneKind == 8 && game.zoneFlash > 0))) return;
    Enemy::move(game, i, dt);
}
