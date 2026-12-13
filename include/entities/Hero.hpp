#pragma once

#include "Character.hpp"

class Hero : public Character {
private:
    int level_ = 1;
    int exp_ = 0;

public:
    Hero(const std::string& name, const Stats& stats = {120, 15, 25, 8})
        : Character(name, stats) {}

    int getLevel() const { return level_; }
    int getExp() const { return exp_; }
    void gainExp(int amount);

    int getMaxHp() const override { return BaseStats_.maxHp; }
    int getAttack() const override { return BaseStats_.attack; }
    int getDefense() const override { return BaseStats_.defense; }
    int getSpeed() const override { return BaseStats_.speed; }
};