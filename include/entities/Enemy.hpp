#pragma once

#include "Hero.hpp"

class Enemy : public Character {
    protected:
        int expReward_ = 0;
        Direction facingDir_;
        int sightRange_ = 0;

    public:
        Enemy(const std::string& name, const Stats& stats, int expReward,
                Direction facingDir = Direction::South, int sightRange = 3)
        : Character(name, stats), expReward_(expReward), facingDir_(facingDir), sightRange_(sightRange) {}

        // getters for room renderer
        int getExpReward() const { return expReward_; }
        Direction getFacingDirection() const { return facingDir_; }
        int getSightRange() const { return sightRange_; }

        virtual void specialCombatAction(Hero& target) = 0;
        bool canSeeHero(Position heroPos) const;



        


};