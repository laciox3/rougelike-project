#include "combat/AttackPatterns.hpp"

#include <cmath>

// RainPattern
void RainPattern::reset() {
    spawnTimer_ = 0.f;
    step_ = 0;
}
void RainPattern::update(float dt, DodgeArena& arena) {
    spawnTimer_ += dt;

    float interval = 0.30f;

    while (spawnTimer_ >= interval) {
        spawnTimer_ -= interval;

        float startX = 16.f + std::fmod(step_ * 67.f, arena.getWidth() - 32.f);
        arena.spawnProjectile(Projectile{{startX, 0.f}, {0.f, 130.f}, 5.f});

        ++step_;
    }
}

// SideWavePattern
void SideWavePattern::reset() {
    spawnTimer_ = 0.f;
    waveIndex_ = 0;
}

void SideWavePattern::update(float dt, DodgeArena& arena) {
    spawnTimer_ += dt;

    float interval = 0.90f;

    float startX = 0.f;
    float vx = 0.f;

    while (spawnTimer_ >= interval) {
        spawnTimer_ -= interval;
        if (waveIndex_ % 2 == 0) {
            startX = 0.f;
            vx = 110.f;
        } else {
            startX = arena.getWidth();
            vx = -110.f;
        }

        float gapY = 0.f;

        switch (waveIndex_ % 3) {
            case 0:
                gapY = 60.f;
                break;

            case 1:
                gapY = 180.f;
                break;

            case 2:
                gapY = 120.f;
                break;
        }

        for (float y = 12.f; y < arena.getHeight(); y += 24.f) {
            if (std::abs(y - gapY) < 32.f)
                continue;
            else
                arena.spawnProjectile({{startX, y}, {vx, 0.f}, 6.f});
        }

        ++waveIndex_;
    }
}

// AimedBurstPAttern
void AimedBurstPattern::reset() {
    spawnTimer_ = 0.f;
    shotIndex_ = 0;
}

void AimedBurstPattern::update(float dt, DodgeArena& arena) {
    spawnTimer_ += dt;

    float interval = 0.55f;
    Vec2 target = arena.getPlayerPos();

    float startX = 0.f;
    float startY = 0.f;

    while (spawnTimer_ >= interval) {
        spawnTimer_ -= interval;

        switch (shotIndex_ % 4) {
            case 0: // up
                startX = arena.getWidth() / 2;
                startY = 0.f;
                break;

            case 1: // right
                startX = arena.getWidth();
                startY = arena.getHeight() / 2;
                break;

            case 2: // down
                startX = arena.getWidth() / 2;
                startY = arena.getHeight();
                break;

            case 3: // left
                startX = 0.f;
                startY = arena.getHeight() / 2;
                break;
        }

        float dx = target.x - startX, dy = target.y - startY;
        float len = std::sqrt(dx * dx + dy * dy);

        float vx = 0.f;
        float vy = 0.f;

        float SPEED = 150.f;
        if (len > 0.001f) {
            vx = (dx / len) * SPEED;
            vy = (dy / len) * SPEED;
        }

        arena.spawnProjectile({{startX, startY}, {vx, vy}, 6.f});
        ++shotIndex_;
    }
}