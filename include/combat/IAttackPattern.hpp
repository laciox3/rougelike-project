#pragma once

#include "combat/DodgeArena.hpp"

class IAttackPattern {
public:
    virtual ~IAttackPattern() = default;

    virtual void reset() = 0;                             // reset timer
    virtual void update(float dt, DodgeArena& arena) = 0; // count time, spawn projectiles
};