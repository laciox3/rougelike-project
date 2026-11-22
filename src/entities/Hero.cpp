#include "entities/Hero.hpp"

void Hero::setPosition(int x, int y) {
    roomPos_.x = x;
    roomPos_.y = y;
}

void Hero::gainExp(int amount) {
    exp_ += amount;
    if (exp_ >= 100) {
        level_ += exp_ / 100;
        exp_ %= 100;
    }
}