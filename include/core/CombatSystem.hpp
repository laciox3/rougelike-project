#pragma once

#include "entities/Hero.hpp"
#include "entities/Enemy.hpp"

class BattleSystem {
    private:
        Hero& hero_;
        Enemy& enemy_;
        bool battleActive_ = false;

    public:
        BattleSystem(Hero& hero, Enemy& enemy);
        ~BattleSystem() = default;

        void battleLoop();

        int chooseCombatAction();

        void attack();
        void inventory();
        void run();
    
};