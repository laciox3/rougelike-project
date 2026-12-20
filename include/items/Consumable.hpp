#pragma once

#include "items/Item.hpp"

#include <memory>

class Hero; // forward declaration

class Consumable : public Item {
public:
    Consumable(const std::string& name, const std::string& description)
        : Item(name, description) {}

    virtual bool canUse(const Hero& user) const = 0;
    virtual std::string use(Hero& user) = 0;

    virtual std::unique_ptr<Consumable> clone() const = 0; // makes copy of consumable

    ItemType getType() const override { return ItemType::Consumable; }
    CollectResult tryCollect(Hero& hero) override;
    bool replaceSlot(Hero& hero, size_t index) override;
};