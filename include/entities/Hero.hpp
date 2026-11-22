#pragma once

#include "Character.hpp"
#include "core/Position.hpp"


class Hero : public Character {
    private:
        int level_ = 1;
        int exp_ = 0;
        Position roomPos_;

    public:
        Hero(const std::string& name, const Stats& stats)
        : Character(name, stats) {}

        int getLevel() const { return level_; }
        int getExp() const { return exp_; }
        Position getPosition() const { return roomPos_; }
        void gainExp(int amount);
        void setPosition(int x, int y);
        virtual std::string getClassName() const = 0;
};