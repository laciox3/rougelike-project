#include "entities/Hero.hpp"

Hero::Hero(const std::string& name, const Stats& stats)
    : Character(name, stats) {}

int Hero::gainExp(int amount) {
    exp_ += amount;
    int levelsGained = 0;
    while (exp_ >= 100) {
        exp_ -= 100;
        ++level_;
        ++levelsGained;

        BaseStats_.maxHp += 10;
        BaseStats_.attack += 2;
        BaseStats_.defense += 2;
        BaseStats_.speed += 1;

        heal(10);
    }

    return levelsGained;
}

// consumable methods
const Inventory& Hero::getInventory() const {
    return inventory_;
}

bool Hero::addConsumable(std::unique_ptr<Consumable> consumable) {
    return inventory_.addConsumable(std::move(consumable));
}

Consumable* Hero::getConsumable(size_t index) {
    return inventory_.getConsumable(index);
}

bool Hero::removeConsumable(size_t index) {
    return inventory_.removeConsumable(index);
}

bool Hero::addRelic(std::unique_ptr<Relic> relic) {
    int oldMaxHp = getMaxHp();
    bool add = inventory_.addRelic(std::move(relic));
    if (add) {
        int diff = getMaxHp() - oldMaxHp;
        if (diff > 0)
            heal(diff);
        else
            clampHp();
    }

    return add;
}

bool Hero::hasFreeConsumableSlot() const {
    return inventory_.hasFreeConsumableSlot();
}

bool Hero::replaceConsumable(size_t index, std::unique_ptr<Consumable> consumable) {
    return inventory_.replaceConsumable(index, std::move(consumable));
}

// relic methods
bool Hero::replaceRelic(size_t index, std::unique_ptr<Relic> relic) {
    int oldMaxHp = getMaxHp();
    bool replace = inventory_.replaceRelic(index, std::move(relic));
    if (replace) {
        int diff = getMaxHp() - oldMaxHp;
        if (diff > 0)
            heal(diff);
        else
            clampHp();
    }

    return replace;
}

bool Hero::hasFreeRelicSlot() const {
    return inventory_.hasFreeRelicSlot();
}