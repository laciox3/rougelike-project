#pragma once

#include "items/Item.hpp"
#include "items/Ability.hpp"

#include <memory>

class AbilityScroll : public Item {
private:
    std::unique_ptr<Ability> ability_;

public:
    AbilityScroll(std::unique_ptr<Ability> ability)
        : Item(ability ? "Scroll: " + ability->getName() : "Empty Scroll",
               ability ? ability->getDescription() : "No ability"),
          ability_(std::move(ability)) {}

    ItemType getType() const override {
        return ItemType::AbilityScroll;
    }
    const Ability* getAbility() const { return ability_.get(); } // for ui
    CollectResult tryCollect(Hero& hero) override;
    bool replaceSlot(Hero& hero, size_t index) override;
};