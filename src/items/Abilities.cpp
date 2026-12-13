#include "items/Abilities.hpp"

#include <algorithm>

bool Ability::restorePP(int amount) {
    if (curPP_ >= maxPP_ || maxPP_ < 0 || amount <= 0) return false;

    curPP_ = std::min(maxPP_, curPP_ + amount);
    return true;
}