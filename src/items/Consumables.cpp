#include "items/Consumables.hpp"
#include "entities/Hero.hpp"

// health potion
bool HealthPotion::canUse(const Hero& user) const {
    return user.getHp() < user.getMaxHp();
}

std::string HealthPotion::use(Hero& user) {
    int heal = user.heal(40);
    return user.getName() + " used " + name_ + " and restored " + std::to_string(heal) + " HP!";
}

std::unique_ptr<Consumable> HealthPotion::clone() const {
    return std::make_unique<HealthPotion>(*this);
}

// greater health potion
bool GreaterHealthPotion::canUse(const Hero& user) const {
    return user.getHp() < user.getMaxHp();
}

std::string GreaterHealthPotion::use(Hero& user) {
    int heal = user.heal(100);
    return user.getName() + " used " + name_ + " and restored " + std::to_string(heal) + " HP!";
}

std::unique_ptr<Consumable> GreaterHealthPotion::clone() const {
    return std::make_unique<GreaterHealthPotion>(*this);
}

// consumable methods
CollectResult Consumable::tryCollect(Hero& hero) {
    if (!hero.hasFreeConsumableSlot()) return CollectResult::NeedsConsumableSwap;

    hero.addConsumable(clone());
    return CollectResult::Collected;
}

bool Consumable::replaceSlot(Hero& hero, size_t index) {
    return hero.replaceConsumable(index, clone());
}