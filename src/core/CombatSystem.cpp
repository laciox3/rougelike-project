#include "core/CombatSystem.hpp"
#include "core/Game.hpp"
#include <iostream>

BattleSystem::BattleSystem(Hero& hero, Enemy& enemy) : hero_(hero), enemy_(enemy) {}

void BattleSystem::attack() {
    if (hero_.getSpeed() >= enemy_.getSpeed()) {
        enemy_.takeDamage(hero_.getAttack()); // should choose ability (1 of 4)

        if (enemy_.isAlive() == false) return;

        enemy_.specialCombatAction(hero_);
    }
    else {
        enemy_.specialCombatAction(hero_);

        if (hero_.isAlive() == false) return;

        enemy_.takeDamage(hero_.getAttack());

    }
}

void BattleSystem::inventory() {
    std::cout << "Inventory not implemented yet." << "\n";
}

void BattleSystem::run() {
    std::cout << "You ran away!" << "\n";
    battleActive_ = false;
}

int BattleSystem::chooseCombatAction() {
    int action = 0;

    std::cout << "Choose combat action: " << "\n";
    std::cout << "1 - Attack" << "\n";
    std::cout << "2 - Inventory" << "\n";
    std::cout << "3 - Run" << "\n";

    std::cin >> action;

    return action;
}

void BattleSystem::battleLoop() {
    battleActive_ = true;

    while (battleActive_ == true) {
        int action = chooseCombatAction();

        switch(action) { // 1 - Attack | 2 - Inventory | 3 - Run
            case 1:
                attack();

                if (enemy_.isAlive() == false) {
                    hero_.gainExp(enemy_.getExpReward());
                    battleActive_ = false;
                }

                if (hero_.isAlive() == false) {
                    // TODO: implement gameover
                    battleActive_ = false;
                }

                break;
            case 2:
                inventory();
                break;

            case 3:
                run();
                break;
        }
    }
}
    
