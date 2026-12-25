#pragma once

#include "Enemy.hpp"
#include "combat/AttackPatterns.hpp"

// fast and weak
class Goblin : public Enemy {
public:
    Goblin(Direction facingDir = Direction::South)
        : Enemy("Goblin", Stats{.maxHp = 45, .attack = 12, .defense = 5, .speed = 15},
                25, facingDir, 3, false, std::make_unique<RainPattern>()) {}

    int specialCombatAction(Hero& target) override;
};

// slow and strong
class Skeleton : public Enemy {
public:
    Skeleton(Direction facingDir = Direction::South)
        : Enemy("Skeleton", Stats{.maxHp = 70, .attack = 16, .defense = 18, .speed = 7},
                45, facingDir, 4, false, std::make_unique<SideWavePattern>()) {}

    int specialCombatAction(Hero& target) override;
};

// very strong
class Boss : public Enemy {
public:
    Boss(Direction facingDir = Direction::South)
        : Enemy("Boss", Stats{.maxHp = 100, .attack = 22, .defense = 20, .speed = 10},
                150, facingDir, 5, true, std::make_unique<AimedBurstPattern>()) {}

    int specialCombatAction(Hero& target) override;
};