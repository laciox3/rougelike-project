#pragma once

#include "entities/Character.hpp"
#include "combat/IAttackPattern.hpp"

#include <vector>
#include <memory>

class Hero; // forward decalaration

class Enemy : public Character {
protected:
    int expReward_ = 0;
    Direction facingDir_;
    int sightRange_ = 0;
    bool dropsRelic_ = false;

    std::unique_ptr<IAttackPattern> attackPattern_;

public:
    Enemy(const std::string& name, const Stats& stats, int expReward,
          Direction facingDir = Direction::South, int sightRange = 3,
          bool dropsRelic = false, std::unique_ptr<IAttackPattern> attackPattern = nullptr)
        : Character(name, stats), expReward_(expReward),
          facingDir_(facingDir), sightRange_(sightRange),
          dropsRelic_(dropsRelic), attackPattern_(std::move(attackPattern)) {}

    // getters for room renderer
    int getExpReward() const { return expReward_; }
    Direction getFacingDirection() const { return facingDir_; }
    int getSightRange() const { return sightRange_; }
    bool dropsRelic() const { return dropsRelic_; }

    // attack methods
    void resetAttack() {
        if (attackPattern_) attackPattern_->reset();
    }

    void updateAttack(float dt, DodgeArena& arena) {
        if (attackPattern_) attackPattern_->update(dt, arena);
    }

    // delete later
    virtual int specialCombatAction(Hero& target) = 0;

    bool canSeeHero(Position heroPos) const;

    std::vector<Position> getSightTiles() const;
};