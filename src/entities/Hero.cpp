#include "entities/Hero.hpp"
#include "items/Abilities.hpp"

Hero::Hero(const std::string& name, const Stats& stats)
    : Character(name, stats) { abilities_.push_back(std::make_unique<BasicAttack>()); }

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

// abilities methods

const std::vector<std::unique_ptr<Ability>>& Hero::getAbilities() const {
    return abilities_;
}

Ability* Hero::getAbility(size_t index) {
    return index >= abilities_.size() ? nullptr : abilities_[index].get();
}

bool Hero::hasFreeAbilitySlot() const {
    return abilities_.size() < MAX_ABILITIES;
}

bool Hero::addAbility(std::unique_ptr<Ability> ability) {
    if (!ability || !hasFreeAbilitySlot()) return false;
    abilities_.push_back(std::move(ability));
    return true;
}

bool Hero::replaceAbility(size_t index, std::unique_ptr<Ability> ability) {
    if (!ability || index >= abilities_.size() || index == 0) return false;
    abilities_[index] = std::move(ability);
    return true;
}

void Hero::restoreAllAbilitiesPP() {
    for (const auto& ability : abilities_) {
        ability->restorePP();
    }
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