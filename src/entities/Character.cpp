#include "entities/Character.hpp"

#include <algorithm>

int Character::takeDamage(int amount) {
    int damage = std::max(static_cast<int>(amount * (100.0 / (100.0 + getDefense()))), 1);
    currentHp_ = std::max(0, currentHp_ - damage);

    return damage;
}

void Character::heal(int amount) {
    currentHp_ = std::min(getMaxHp(), currentHp_ + amount);
}

void Character::setPosition(int x, int y) {
    roomPos_.x = x;
    roomPos_.y = y;
}
