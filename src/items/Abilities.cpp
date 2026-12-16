#include "items/Abilities.hpp"
#include "entities/Hero.hpp"
#include "entities/Enemy.hpp"

#include <algorithm>

bool Ability::restorePP(int amount) {
    if (curPP_ >= maxPP_ || maxPP_ < 0 || amount <= 0) return false;

    curPP_ = std::min(maxPP_, curPP_ + amount);
    return true;
}

std::string BasicAttack::execute(Hero& user, Enemy& target) {
    int damage = target.takeDamage(user.getAttack());
    return user.getName() + " used " + name_ + " on " + target.getName() + " for " + std::to_string(damage) + " dmg!";
}

std::string Slash::execute(Hero& user, Enemy& target) {
    int damage = target.takeDamage(static_cast<int>(user.getAttack() * 1.5));
    return user.getName() + " used " + name_ + " on " + target.getName() + " for " + std::to_string(damage) + " dmg!";
}

std::string Drain::execute(Hero& user, Enemy& target) {
    int damage = target.takeDamage(static_cast<int>(user.getAttack() * 0.75));
    int heal = user.heal(std::max(1, static_cast<int>(damage * 0.5)));
    return user.getName() + " used " + name_ + " on " + target.getName() + " for " + std::to_string(damage) + " dmg\nand healed for " + std::to_string(heal) + " HP!";
}

std::string Heal::execute(Hero& user, Enemy& target) {
    int heal = user.heal(static_cast<int>(user.getMaxHp() * 0.3));
    return user.getName() + " used " + name_ + " and restored " + std::to_string(heal) + " HP!";
}

std::string Ability::use(Hero& user, Enemy& target) {
    if (!isUsable()) return "Not enough Power Points!!!";
    if (maxPP_ > 0) curPP_--;
    return execute(user, target);
}