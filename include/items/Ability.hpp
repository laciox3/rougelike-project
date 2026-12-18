#pragma once

#include <string>

// forward declarations
class Hero;
class Enemy;

class Ability {
protected:
    std::string name_;
    std::string description_;
    int maxPP_; // how many times hero can use ability
    int curPP_;

    virtual std::string execute(Hero& user, Enemy& target) = 0; // action text on ability cast

public:
    Ability(std::string name, std::string description, int maxPP) : name_(name), description_(description), maxPP_(maxPP) {
        curPP_ = maxPP;
    }

    virtual ~Ability() = default;

    virtual std::string getName() const { return name_; }
    virtual std::string getDescription() const { return description_; }
    virtual int getMaxPP() const { return maxPP_; }
    virtual int getCurPP() const { return curPP_; }

    bool isUsable() const { return maxPP_ < 0 || curPP_ > 0; } // cant use ability if 0

    void restorePP() { curPP_ = maxPP_; } // change PP with potions or else

    std::string use(Hero& user, Enemy& target); // template method for execute(), getCurPP()

    bool hasInfinitePP() const { return maxPP_ < 0; }
};