#pragma once

#include "entities/Hero.hpp"
#include "entities/Enemy.hpp"

#include <string>

class CombatSystem {
    private:
        Hero& hero_;
        Enemy& enemy_;
        bool battleActive_ = true;
        std::string battleLog_;

        void heroTurn();
        void enemyTurn();

        void checkBattleEnd();

    public:
        CombatSystem(Hero& hero, Enemy& enemy);
        ~CombatSystem() = default;

        bool isActive() const { return battleActive_; }

        void attack();
        void inventory();
        void run();

        const Hero& getHero() const { return hero_; }
        const Enemy& getEnemy() const { return enemy_; }

        // save text to string instead of printing
        const std::string& getBattleLog() const { return battleLog_; } 
};