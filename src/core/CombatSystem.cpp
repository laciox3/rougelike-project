#include "core/CombatSystem.hpp"
#include <iostream>

CombatSystem::CombatSystem(Hero& hero, Enemy& enemy) : hero_(hero), enemy_(enemy) {
    battleLog_ = "Encountered " + enemy.getName() + "!\nChoose your action...";
}

void CombatSystem::heroTurn(Ability& ability) {
    std::string log = ability.use(hero_, enemy_);
    battleLog_ += log + "\n\n";
}

void CombatSystem::enemyTurn() {
    int damageTaken = enemy_.specialCombatAction(hero_);
    battleLog_ += "Enemy attacked " + hero_.getName() + " for " + std::to_string(damageTaken) + " damage!\n\n";
}

void CombatSystem::checkBattleEnd() {
    if (enemy_.isAlive() == false) {
        hero_.gainExp(enemy_.getExpReward());
        battleLog_ = "You defeated " + enemy_.getName() + " and gained " + std::to_string(enemy_.getExpReward()) + " EXP!\n";
        battleActive_ = false;
    }

    if (hero_.isAlive() == false) {
        battleActive_ = false;
    }
}

void CombatSystem::attack(size_t abilityIndex) {
    if (!battleActive_) return;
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

    menuState_ = CombatMenuState::Main;

    if (hero_.getSpeed() >= enemy_.getSpeed()) {
        heroTurn(*ability);
        if (enemy_.isAlive()) enemyTurn();
    } else {
        enemyTurn();
        if (hero_.isAlive()) heroTurn(*ability);
    }

    checkBattleEnd();
}

void CombatSystem::inventory() {
    if (!battleActive_) return;
    battleLog_ = "Inventory not implemented yet.";
}

void CombatSystem::run() {
    if (!battleActive_) return;
    battleLog_ = "You ran away!";
    battleActive_ = false;
}

void CombatSystem::setMenuState(CombatMenuState state) {
    menuState_ = state;

    if (state == CombatMenuState::AbilitySelect) {
        battleLog_ = "Choose an ability...\n\n";
    } else if (state == CombatMenuState::Main) {
        battleLog_ = "Choose your action...";
    }
}