#include "combat/AttackPatterns.hpp"

#include <algorithm>
#include <cmath>

// RainPattern
void RainPattern::reset() {
    spawnTimer_ = 0.11f;
}

void RainPattern::update(float dt, DodgeArena& arena) {
    spawnTimer_ += dt;

    const float interval = 0.11f;
    const float cellSize = 16.f;
    const int numCols = std::max(1, static_cast<int>(arena.getWidth() / cellSize));
    std::uniform_int_distribution<int> colDist(0, numCols - 1);

    while (spawnTimer_ >= interval) {
        spawnTimer_ -= interval;

        int col = colDist(rng_);
        float startX = col * cellSize + cellSize / 2.f;
        arena.spawnProjectile(Projectile{{startX, 0.f}, {0.f, 215.f}, 5.5f});
    }
}

// SideWavePattern
void SideWavePattern::reset() {
    spawnTimer_ = 0.9f;
    waveIndex_ = 0;
}

void SideWavePattern::update(float dt, DodgeArena& arena) {
    spawnTimer_ += dt;

    const float interval = 0.9f;

    while (spawnTimer_ >= interval) {
        spawnTimer_ -= interval;

        const float startX = arena.getWidth();
        const float vx = -175.f;

        float gapY = 120.f;
        switch (waveIndex_ % 5) {
            case 0:
                gapY = 52.f;
                break;
            case 1:
                gapY = 176.f;
                break;
            case 2:
                gapY = 108.f;
                break;
            case 3:
                gapY = 192.f;
                break;
            case 4:
                gapY = 76.f;
                break;
        }

        for (float y = 10.f; y < arena.getHeight(); y += 20.f) {
            if (std::abs(y - gapY) < 25.f) continue;
            arena.spawnProjectile({{startX, y}, {vx, 0.f}, 5.5f});
        }

        ++waveIndex_;
    }
}

// AimedBurstPattern
void AimedBurstPattern::reset() {
    spawnTimer_ = 0.25f;
}

void AimedBurstPattern::update(float dt, DodgeArena& arena) {
    spawnTimer_ += dt;

    const float interval = 0.28f;
    Vec2 target = arena.getPlayerPos();
    std::uniform_int_distribution<int> sideDist(0, 3);

    while (spawnTimer_ >= interval) {
        spawnTimer_ -= interval;

        float startX = 0.f;
        float startY = 0.f;

        switch (sideDist(rng_)) {
            case 0: // up
                startX = arena.getWidth() / 2.f;
                startY = 0.f;
                break;
            case 1: // right
                startX = arena.getWidth();
                startY = arena.getHeight() / 2.f;
                break;
            case 2: // down
                startX = arena.getWidth() / 2.f;
                startY = arena.getHeight();
                break;
            case 3: // left
                startX = 0.f;
                startY = arena.getHeight() / 2.f;
                break;
        }

        float dx = target.x - startX;
        float dy = target.y - startY;
        float len = std::sqrt(dx * dx + dy * dy);

        float dirX = 0.f;
        float dirY = 1.f;
        if (len > 0.001f) {
            dirX = dx / len;
            dirY = dy / len;
        }

        const float speed = 185.f;
        arena.spawnProjectile({{startX, startY}, {dirX * speed, dirY * speed}, 6.f});
    }
}
