#include "core/CombatSystem.hpp"
#include <iostream>

BattleSystem::BattleSystem(Hero& hero, Enemy& enemy) : hero_(hero), enemy_(enemy) {}

void BattleSystem::heroTurn() {
    int damageTaken = enemy_.takeDamage(hero_.getAttack()); // should choose ability (1 of 4)
    std::cout << "Hero attacked " << enemy_.getName() << " for " << damageTaken << " damage!" << "\n";
}

void BattleSystem::enemyTurn() {
    int damageTaken = enemy_.specialCombatAction(hero_);
    std::cout << "Enemy attacked " << hero_.getName() << " for " << damageTaken << " damage!" << "\n";
}

void BattleSystem::checkBattleEnd() {
    if (enemy_.isAlive() == false) {
            hero_.gainExp(enemy_.getExpReward());
            std::cout << "You defeated " << enemy_.getName() << " and gained " << enemy_.getExpReward() << " EXP!" << "\n";
            battleActive_ = false;
        }

    if (hero_.isAlive() == false) {
        battleActive_ = false;
    }
}

void BattleSystem::attack() {
    if (hero_.getSpeed() >= enemy_.getSpeed()) {
        heroTurn();
        if (enemy_.isAlive()) enemyTurn();
    }
    else {
        enemyTurn();
        if (hero_.isAlive()) heroTurn();
    }

    std::cout << "Enemy HP: " << enemy_.getHp() << " / " << enemy_.getMaxHp() << "\n";
    std::cout << "Hero HP: " << hero_.getHp() << " / " << hero_.getMaxHp() << "\n";

    checkBattleEnd();
}

void BattleSystem::inventory() {
    std::cout << "Inventory not implemented yet." << "\n";
}

void BattleSystem::run() {
    std::cout << "You ran away!" << "\n";
    battleActive_ = false;
}