#pragma once

#include "items/Consumable.hpp"

class HealthPotion : public Consumable {
public:
    std::unique_ptr<Consumable> clone() const override;
    HealthPotion() : Consumable("Health Potion", "heal for 40hp") {}

    bool canUse(const Hero& user) const override;
    std::string use(Hero& user) override;
};

class GreaterHealthPotion : public Consumable {
public:
    std::unique_ptr<Consumable> clone() const override;
    GreaterHealthPotion() : Consumable("Greater Health Potion", "heal for 100hp") {}

    bool canUse(const Hero& user) const override;
    std::string use(Hero& user) override;
};