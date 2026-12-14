#include "entities/Character.hpp"

#include <algorithm>

int Character::takeDamage(int amount) {
    int damage = std::max(static_cast<int>(amount * (100.0 / (100.0 + getDefense()))), 1);
    currentHp_ = std::max(0, currentHp_ - damage);

    return damage;
}

int Character::heal(int amount) {
    if (amount <= 0) return 0;
    int before = currentHp_;
    currentHp_ = std::min(getMaxHp(), currentHp_ + amount);
    return currentHp_ - before;
}

void Character::setPosition(int x, int y) {
    roomPos_.x = x;
    roomPos_.y = y;
}
