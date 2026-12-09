#include "core/CombatSystem.hpp"
#include <iostream>

BattleSystem::BattleSystem(Hero& hero, Enemy& enemy) : hero_(hero), enemy_(enemy) {}

void BattleSystem::attack() {
    if (hero_.getSpeed() >= enemy_.getSpeed()) {
        int damageTaken = enemy_.takeDamage(hero_.getAttack()); // should choose ability (1 of 4)

        std::cout << "Hero attacked " << enemy_.getName() << " for " << damageTaken << " damage!" << "\n";

        if (enemy_.isAlive()) {
            damageTaken = enemy_.specialCombatAction(hero_);

            std::cout << "Enemy attacked " << hero_.getName() << " for " << damageTaken << " damage!" << "\n";
        }
    }
    else {
        int damageTaken = enemy_.specialCombatAction(hero_);
       
        std::cout << "Enemy attacked " << hero_.getName() << " for " << damageTaken << " damage!" << "\n";

        if (hero_.isAlive()) {
            damageTaken = enemy_.takeDamage(hero_.getAttack());
            std::cout << "Hero attacked " << enemy_.getName() << " for " << damageTaken << " damage!" << "\n";
        }
    }

    std::cout << "Enemy HP: " << enemy_.getHp() << " / " << enemy_.getMaxHp() << "\n";
    std::cout << "Hero HP: " << hero_.getHp() << " / " << hero_.getMaxHp() << "\n";

    if (enemy_.isAlive() == false) {
            hero_.gainExp(enemy_.getExpReward());
            std::cout << "You defeated " << enemy_.getName() << " and gained " << enemy_.getExpReward() << " EXP!" << "\n";
            battleActive_ = false;
        }

       if (hero_.isAlive() == false) {
            // TODO: implement gameover
            battleActive_ = false;
        }
}

void BattleSystem::inventory() {
    std::cout << "Inventory not implemented yet." << "\n";
}

void BattleSystem::run() {
    std::cout << "You ran away!" << "\n";
    battleActive_ = false;
}