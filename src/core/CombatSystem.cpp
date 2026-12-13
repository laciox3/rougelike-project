#include "core/CombatSystem.hpp"
#include <iostream>

CombatSystem::CombatSystem(Hero& hero, Enemy& enemy) : hero_(hero), enemy_(enemy) {
    battleLog_ = "Encountered " + enemy.getName() + "!\nChoose your action...";
}

void CombatSystem::heroTurn(Ability& ability) {
    std::string log = ability.use(hero_, enemy_);
    battleLog_ += log + "\n";
}

void CombatSystem::enemyTurn() {
    int damageTaken = enemy_.specialCombatAction(hero_);
    battleLog_ += "Enemy attacked " + hero_.getName() + " for " + std::to_string(damageTaken) + " damage!\n";
}

void CombatSystem::checkBattleEnd() {
    if (enemy_.isAlive() == false) {
        hero_.gainExp(enemy_.getExpReward());
        std::cout << "You defeated " << enemy_.getName() << " and gained " << enemy_.getExpReward() << " EXP!" << "\n";
        battleActive_ = false;
    }

    if (hero_.isAlive() == false) {
        battleActive_ = false;
    }
}

void CombatSystem::attack(size_t abilityIndex) {
    battleLog_.clear();

    Ability* ability = hero_.getAbility(abilityIndex);

    if (ability == nullptr) {
        battleLog_ = "No ability in this slot!";
        return;
    }

    if (!ability->isUsable()) {
        battleLog_ = "Not enough Power Points!";
        return;
    }

    if (hero_.getSpeed() >= enemy_.getSpeed()) {
        heroTurn(*ability);
        if (enemy_.isAlive()) enemyTurn();
    } else {
        enemyTurn();
        if (hero_.isAlive()) heroTurn(*ability);
    }

    std::cout << "Enemy HP: " << enemy_.getHp() << " / " << enemy_.getMaxHp() << "\n";
    std::cout << "Hero HP: " << hero_.getHp() << " / " << hero_.getMaxHp() << "\n";

    checkBattleEnd();
}

void CombatSystem::inventory() {
    std::cout << "Inventory not implemented yet." << "\n";
    battleLog_ = "Inventory not implemented yet.";
}

void CombatSystem::run() {
    std::cout << "You ran away!" << "\n";
    battleActive_ = false;
}