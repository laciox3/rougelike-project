#include "entities/Enemies.hpp"
#include "entities/Hero.hpp"

// normal attack
int Goblin::specialCombatAction(Hero& target) {
    return target.takeDamage(getAttack());
}

// deal more dmg when < 50% hp
int Skeleton::specialCombatAction(Hero& target) {
    if (getHp() < getMaxHp() / 2) {
        return target.takeDamage(static_cast<int>(getAttack() * 1.5));
    } else
        return target.takeDamage(getAttack());
}

// heal on attack
int Boss::specialCombatAction(Hero& target) {
    int dealt = target.takeDamage(getAttack());
    heal(static_cast<int>(dealt * 0.3));
    return dealt;
}
