#pragma once

#include "core/Position.hpp"
#include "core/Stats.hpp"

#include <string>
#include <algorithm>

class Character {
protected:
    std::string name_;
    Stats BaseStats_;
    int currentHp_;
    Position roomPos_;

    void clampHp() { currentHp_ = std::min(currentHp_, getMaxHp()); }

public:
    Character(const std::string& name, const Stats& stats)
        : name_(name), BaseStats_(stats), currentHp_(stats.maxHp) {}

    virtual ~Character() = default;

    // Stats methods
    int getHp() const { return currentHp_; }
    std::string getName() const { return name_; }
    virtual int getMaxHp() const { return BaseStats_.maxHp; }
    virtual int getAttack() const { return BaseStats_.attack; }
    virtual int getDefense() const { return BaseStats_.defense; }
    virtual int getSpeed() const { return BaseStats_.speed; }

    // Position methods
    Position getPosition() const { return roomPos_; }
    void setPosition(int x, int y);

    // Combat methods
    int takeDamage(int amount);
    int heal(int amount);
    bool isAlive() const { return currentHp_ > 0; }
};