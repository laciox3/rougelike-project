#pragma once

#include <vector>

struct Vec2 {
    float x = 0.f;
    float y = 0.f;
};

struct Projectile {
    Vec2 pos;
    Vec2 vel;
    float radius;
};

class DodgeArena {
private:
    // arena window size
    float width_ = 240.f;
    float height_ = 240.f;

    Vec2 playerPos_ = {width_ / 2.f, height_ / 2.f};
    float playerRadius_ = 7.f;

    std::vector<Projectile> projectiles_;

    float remainingTime_ = 10.f;
    float invulnerabilityTimer_ = 0.f;
    static constexpr float INVULNERABILITY_DURATION = 0.7f;

public:
    void startPhase(float duration = 10.0f); // center player, clear variables
    bool isFinished() const;                // check if time is out

    void spawnProjectile(const Projectile& projectile); // add projectile to vector

    bool update(float dt, Vec2 moveInput, float playerSpeed); // true if hero got hit

    // getters
    float getWidth() const { return width_; }
    float getHeight() const { return height_; }
    Vec2 getPlayerPos() const { return playerPos_; }
    float getPlayerRadius() const { return playerRadius_; }
    bool isInvulnerable() const { return invulnerabilityTimer_ > 0.f; }
    float getRemainingTime() const { return remainingTime_; }
    const std::vector<Projectile>& getProjectiles() const { return projectiles_; }
};