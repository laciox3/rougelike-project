#include "combat/DodgeArena.hpp"

#include <algorithm>
#include <cmath>

void DodgeArena::startPhase(float duration) {
    playerPos_ = {width_ / 2.f, height_ / 2.f};
    projectiles_.clear();
    invulnerabilityTimer_ = 0.f;
    remainingTime_ = duration;
}

bool DodgeArena::isFinished() const {
    return remainingTime_ <= 0.f;
}

void DodgeArena::spawnProjectile(const Projectile& projectile) {
    if (projectile.radius > 0.f) projectiles_.push_back(projectile);
}

bool DodgeArena::update(float dt, Vec2 moveInput, float playerSpeed) {
    if (dt <= 0.f || isFinished()) return false;

    remainingTime_ = std::max(remainingTime_ - dt, 0.f);
    invulnerabilityTimer_ = std::max(invulnerabilityTimer_ - dt, 0.f);

    // calculate movement norm
    float norm = std::sqrt(moveInput.x * moveInput.x + moveInput.y * moveInput.y);

    if (norm > 1.f) {
        moveInput.x /= norm;
        moveInput.y /= norm;
    }

    playerPos_.x += moveInput.x * playerSpeed * dt;
    playerPos_.y += moveInput.y * playerSpeed * dt;

    playerPos_.x = std::clamp(playerPos_.x, playerRadius_, width_ - playerRadius_);
    playerPos_.y = std::clamp(playerPos_.y, playerRadius_, height_ - playerRadius_);

    // change position for each projectile
    for (auto& projectile : projectiles_) {
        projectile.pos.x += projectile.vel.x * dt;
        projectile.pos.y += projectile.vel.y * dt;
    }

    bool wasHit = false;

    // check if player was hit and erease projectile
    std::erase_if(projectiles_, [&](const Projectile& p) {
        float dx = p.pos.x - playerPos_.x;
        float dy = p.pos.y - playerPos_.y;
        float rSum = playerRadius_ + p.radius;

        if (!isInvulnerable() && (dx * dx + dy * dy) <= (rSum * rSum)) {
            wasHit = true;
            invulnerabilityTimer_ = INVULNERABILITY_DURATION;
            return true;
        }

        if (p.pos.x < -40.f || p.pos.x > width_ + 40.f ||
            p.pos.y < -40.f || p.pos.y > height_ + 40.f) {

            return true;
        }

        return false;
    });

    return wasHit;
}