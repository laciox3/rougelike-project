#include "entities/Hero.hpp"
#include "items/Abilities.hpp"

Hero::Hero(const std::string& name, const Stats& stats)
    : Character(name, stats) { abilities_.push_back(std::make_unique<BasicAttack>()); }

void Hero::gainExp(int amount) {
    exp_ += amount;
    if (exp_ >= 100) {
        level_ += exp_ / 100;
        exp_ %= 100;
    }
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
    if (!ability || index >= abilities_.size()) return false;
    abilities_[index] = std::move(ability);
    return true;
}