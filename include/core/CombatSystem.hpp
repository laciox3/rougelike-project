#pragma once

#include "entities/Hero.hpp"
#include "entities/Enemy.hpp"

class BattleSystem {
    private:
        Hero& hero_;
        Enemy& enemy_;
        bool battleActive_ = true;

    public:
        BattleSystem(Hero& hero, Enemy& enemy);
        ~BattleSystem() = default;

        bool isActive() const { return battleActive_; }

        void attack();
        void inventory();
        void run();
    
};