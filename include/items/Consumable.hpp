#pragma once

#include "items/Item.hpp"

class Hero; // forward declaration

class Consumable : public Item {
public:
    Consumable(const std::string& name, const std::string& description)
        : Item(name, description) {}

    virtual bool canUse(const Hero& user) const = 0;
    virtual std::string use(Hero& user) = 0;
};