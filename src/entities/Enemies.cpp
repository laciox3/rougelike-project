#include "entities/Enemies.hpp"

// normal attack
void Goblin::specialCombatAction(Hero& target) {
    target.takeDamage(getAttack());
}

// deal more dmg when < 50% hp
void Skeleton::specialCombatAction(Hero& target) {
    if (getHp() < getMaxHp() / 2) {
        target.takeDamage(getAttack() * 1.5);
    }
    else target.takeDamage(getAttack());
}

// heal on attack
void Boss::specialCombatAction(Hero& target) {
    int dealt = target.takeDamage(getAttack());
    heal(static_cast<int>(dealt * 0.3));
}

