#include "entities/Character.hpp"

#include <algorithm>

void Character::takeDamage(int amount) {
    int damage = std::max(static_cast<int>(amount * (100.0 / (100.0 + currentDefence_))), 1);
    currentHp_ = std::max(0, currentHp_ - damage);
}

void Character::heal(int amount) {
    currentHp_ = std::min(BaseStats_.maxHp, currentHp_ + amount);
}
