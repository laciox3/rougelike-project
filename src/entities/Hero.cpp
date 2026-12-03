#include "entities/Hero.hpp"

void Hero::gainExp(int amount) {
    exp_ += amount;
    if (exp_ >= 100) {
        level_ += exp_ / 100;
        exp_ %= 100;
    }
}