#pragma once

#include "entities/Hero.hpp"

class Warrior : public Hero {
    public:
        Warrior(const std::string& name)
        : Hero(name, Stats{.maxHp = 120, .attack = 15, .defense = 25, .speed = 8}) {}

        std::string getClassName() const override { return "Warrior"; }
};