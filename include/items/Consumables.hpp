#pragma once

#include "items/Consumable.hpp"

class HealthPotion : public Consumable {
public:
    HealthPotion() : Consumable("Health Potion", "heal for 40hp") {}

    bool canUse(const Hero& user) const override;
    std::string use(Hero& user) override;
};

class Ether : public Consumable {
public:
    Ether() : Consumable("Ether", "Restore PP for all abilities") {}

    bool canUse(const Hero& user) const override;
    std::string use(Hero& user) override;
};