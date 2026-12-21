#pragma once

#include "entities/Hero.hpp"
#include "entities/Enemy.hpp"

#include <string>

enum class CombatMenuState {
    Main,
    AbilitySelect,
    InventorySelect
};

class CombatSystem {
private:
    Hero& hero_;
    Enemy& enemy_;
    bool battleActive_ = true;
    std::string battleLog_;

    void heroTurn(Ability& ability);
    void enemyTurn();

    void checkBattleEnd();

    CombatMenuState menuState_ = CombatMenuState::Main;

    int levelsGained_ = 0;

public:
    CombatSystem(Hero& hero, Enemy& enemy);
    ~CombatSystem() = default;

    bool isActive() const { return battleActive_; }

    void attack(size_t abilityIndex = 0);
    void useConsumable(size_t itemIndex);
    void run();

    const Hero& getHero() const { return hero_; }
    const Enemy& getEnemy() const { return enemy_; }
    int getLevelsGained() const { return levelsGained_; }

    // save text to string instead of printing
    const std::string& getBattleLog() const { return battleLog_; }

    // getter and setter for menu state
    CombatMenuState getMenuState() const { return menuState_; }
    void setMenuState(CombatMenuState state);
};