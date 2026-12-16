#pragma once

#include "items/Ability.hpp"

class BasicAttack : public Ability {
public:
    BasicAttack() : Ability("Basic Attack", "Starter attack with infinite PP", -1) {}

    std::string execute(Hero& user, Enemy& target) override;
};

class Slash : public Ability {
public:
    Slash() : Ability("Slash", "Deal 1,5 x attack", 15) {}

    std::string execute(Hero& user, Enemy& target) override;
};

class Drain : public Ability {
public:
    Drain() : Ability("Drain", "Deal 0.75 x attack, heal for 50% of it", 10) {}

    std::string execute(Hero& user, Enemy& target) override;
};

class Heal : public Ability {
public:
    Heal() : Ability("Heal", "Heal 30% of max HP", 7) {}

    std::string execute(Hero& user, Enemy& target) override;
};