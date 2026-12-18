#include "items/Consumables.hpp"
#include "entities/Hero.hpp"

// health potion
bool HealthPotion::canUse(const Hero& user) const {
    return user.getHp() < user.getMaxHp();
}

std::string HealthPotion::use(Hero& user) {
    int heal = user.heal(40);
    return user.getName() + " used " + name_ + " and restored " + std::to_string(heal) + " HP!";
}

// ether
bool Ether::canUse(const Hero& user) const {
    for (const auto& ability : user.getAbilities()) {
        if (!ability->hasInfinitePP() && ability->getCurPP() < ability->getMaxPP())
            return true;
    }

    return false;
}

std::string Ether::use(Hero& user) {
    user.restoreAllAbilitiesPP();
    return user.getName() + " used " + name_ + " and restored PP of all abilities!";
}