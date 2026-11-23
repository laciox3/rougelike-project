#pragma once

#include "entities/Hero.hpp"

class Mage : public Hero {
    public:
        Mage(const std::string& name)
        : Hero(name, Stats{.maxHp = 80, .attack = 24, .defense = 10, .speed = 14}) {}

        std::string getClassName() const override { return "Mage"; }
};