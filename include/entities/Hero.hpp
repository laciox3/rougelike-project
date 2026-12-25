#pragma once

#include "Character.hpp"
#include "items/Inventory.hpp"

#include <vector>
#include <memory>

class Hero : public Character {
private:
    int level_ = 1;
    int exp_ = 0;
    Inventory inventory_;

public:
    Hero(const std::string& name, const Stats& stats = {120, 15, 25, 8});

    int getLevel() const { return level_; }
    int getExp() const { return exp_; }
    int gainExp(int amount);

    int getMaxHp() const override { return BaseStats_.maxHp + inventory_.getTotalRelicBonus().maxHp; }
    int getAttack() const override { return BaseStats_.attack + inventory_.getTotalRelicBonus().attack; }
    int getDefense() const override { return BaseStats_.defense + inventory_.getTotalRelicBonus().defense; }
    int getSpeed() const override { return BaseStats_.speed + inventory_.getTotalRelicBonus().speed; }

    const Inventory& getInventory() const; // ui read

    // consumable methods
    bool addConsumable(std::unique_ptr<Consumable> consumable);
    Consumable* getConsumable(size_t index);
    bool hasFreeConsumableSlot() const;
    bool replaceConsumable(size_t index, std::unique_ptr<Consumable> consumable);
    bool removeConsumable(size_t index);

    // relic methods
    bool addRelic(std::unique_ptr<Relic> relic);
    bool replaceRelic(size_t index, std::unique_ptr<Relic> relic);
    bool hasFreeRelicSlot() const;
};