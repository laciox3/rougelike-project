#pragma once

#include "core/Position.hpp"
#include "core/Stats.hpp"
#include <string>

class Character {
    protected:
        std::string name_;
        Stats BaseStats_;
        int currentHp_;
        int currentDefence_;
        Position roomPos_;

    public:
        Character(const std::string& name, const Stats& stats)
        : name_(name), BaseStats_(stats), currentHp_(stats.maxHp), currentDefence_(stats.defense){}

        virtual ~Character() = default;

        // Stats methods
        int getHp() const { return currentHp_; }
        std::string getName() const { return name_; }
        int getMaxHp() const { return BaseStats_.maxHp; }
        int getAttack() const { return BaseStats_.attack; }
        int getDefense() const { return BaseStats_.defense; }
        int getSpeed() const { return BaseStats_.speed; }
        
        // Position methods
        Position getPosition() const { return roomPos_; }
        void setPosition(int x, int y);

        // Combat methods
        void takeDamage(int amount);
        void heal(int amount);
        bool isAlive() const { return currentHp_ > 0; };
       
        


};