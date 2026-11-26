#pragma once

#include "Character.hpp"


class Hero : public Character {
    private:
        int level_ = 1;
        int exp_ = 0;

    public:
        Hero(const std::string& name, const Stats& stats)
        : Character(name, stats) {}

        int getLevel() const { return level_; }
        int getExp() const { return exp_; }
        void gainExp(int amount);
        virtual std::string getClassName() const = 0;
};