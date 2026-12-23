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
        battleLog_ = "You defeated " + enemy_.getName() + " and gained " + std::to_string(enemy_.getExpReward()) + " EXP!\n";
        battleActive_ = false;

        levelsGained_ = hero_.gainExp(enemy_.getExpReward());
        if (levelsGained_ > 0) {
            battleLog_ += "\nLEVEL UP! Reached level " + std::to_string(hero_.getLevel()) + "!\n";
        }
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

void CombatSystem::useConsumable(size_t itemIndex) {
    if (!battleActive_) return;
    battleLog_.clear();

    Consumable* item = hero_.getConsumable(itemIndex);

    if (item == nullptr) {
        battleLog_ = "No item here...";
        return;
    }

    if (!item->canUse(hero_)) {
        battleLog_ = "You cant use it now...";
        return;
    }

    menuState_ = CombatMenuState::Main;

    std::string log = item->use(hero_);
    battleLog_ = log + "\n\n";
    hero_.removeConsumable(itemIndex);

    if (enemy_.isAlive()) enemyTurn();

    checkBattleEnd();
}

void CombatSystem::run() {
    if (!battleActive_) return;
    battleLog_ = "You ran away!";
    battleActive_ = false;
}

void CombatSystem::setMenuState(CombatMenuState state) {
    menuState_ = state;

    switch (menuState_) {
        case CombatMenuState::Main:
            battleLog_ = "Choose your action...";
            break;

        case CombatMenuState::AbilitySelect:
            battleLog_ = "Choose an ability...\n\n";
            break;

        case CombatMenuState::InventorySelect:
            if (hero_.getInventory().getConsumables().empty()) {
                battleLog_ = "Inventory is empty!";
            } else {
                battleLog_ = "Choose an item...\n\n";
            }
            break;
    }
}