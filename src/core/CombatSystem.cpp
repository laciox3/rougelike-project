#include "core/CombatSystem.hpp"
#include <iostream>

CombatSystem::CombatSystem(Hero& hero, Enemy& enemy) : hero_(hero), enemy_(enemy) {
    battleLog_ = "Encountered " + enemy.getName() + "!\nChoose your action...";
}

void CombatSystem::heroTurn() {
    int damageTaken = enemy_.takeDamage(hero_.getAttack());
    battleLog_ += "Hero attacked " + enemy_.getName() + " for " + std::to_string(damageTaken) + " damage!\n\n";
}

void CombatSystem::enemyTurn() {
    phase_ = CombatPhase::EnemyDodge;
    arena_.startPhase(10.0f);
    enemy_.resetAttack();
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

void CombatSystem::attack() {
    if (phase_ != CombatPhase::PlayerTurn) return;
    if (!battleActive_) return;
    battleLog_.clear();

    menuState_ = CombatMenuState::Main;

    heroTurn();
    checkBattleEnd();

    if (enemy_.isAlive())
        enemyTurn();
    else
        phase_ = CombatPhase::Ended;
}

void CombatSystem::useConsumable(size_t itemIndex) {
    if (phase_ != CombatPhase::PlayerTurn) return;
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

    if (enemy_.isAlive())
        enemyTurn();
    else
        phase_ = CombatPhase::Ended;

    checkBattleEnd();
}

void CombatSystem::run() {
    if (phase_ != CombatPhase::PlayerTurn || !battleActive_) return;
    battleLog_ = "You ran away!";
    battleActive_ = false;
    phase_ = CombatPhase::Ended;
}

void CombatSystem::setMenuState(CombatMenuState state) {
    menuState_ = state;

    switch (menuState_) {
        case CombatMenuState::Main:
            battleLog_ = "Choose your action...";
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

void CombatSystem::update(float dt, Vec2 moveInput) {
    if (!battleActive_ || phase_ != CombatPhase::EnemyDodge) return;

    enemy_.updateAttack(dt, arena_);
    float speed = 120.f + hero_.getSpeed() * 4.f;

    if (arena_.update(dt, moveInput, speed)) {
        hero_.takeDamage(enemy_.getAttack());
        checkBattleEnd();
    }

    if (!hero_.isAlive()) {
        phase_ = CombatPhase::Ended;
        return;
    }

    if (arena_.isFinished()) {
        phase_ = CombatPhase::PlayerTurn;
        battleLog_ = "Choose your action...";
    }
}