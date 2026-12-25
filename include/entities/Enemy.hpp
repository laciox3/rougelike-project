#pragma once

#include "entities/Character.hpp"

#include <vector>

class Hero; // forward decalaration

class Enemy : public Character {
protected:
    int expReward_ = 0;
    Direction facingDir_;
    int sightRange_ = 0;
    bool dropsRelic_ = false;

public:
    Enemy(const std::string& name, const Stats& stats, int expReward,
          Direction facingDir = Direction::South, int sightRange = 3, bool dropsRelic = false)
        : Character(name, stats), expReward_(expReward), facingDir_(facingDir), sightRange_(sightRange), dropsRelic_(dropsRelic) {}

    // getters for room renderer
    int getExpReward() const { return expReward_; }
    Direction getFacingDirection() const { return facingDir_; }
    int getSightRange() const { return sightRange_; }
    bool dropsRelic() const { return dropsRelic_; }

    virtual int specialCombatAction(Hero& target) = 0;
    bool canSeeHero(Position heroPos) const;

    std::vector<Position> getSightTiles() const;
};