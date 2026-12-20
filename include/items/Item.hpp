#pragma once

#include <string>

class Hero;

enum class CollectResult {
    Collected,
    NeedsAbilitySwap,
    NeedsRelicSwap,
    NeedsConsumableSwap,
    Failed
};

enum class ItemType {
    Consumable,
    Relic,
    AbilityScroll
};

class Item {
protected:
    std::string name_;
    std::string description_;

public:
    Item(std::string name, std::string description) : name_(name), description_(description) {}
    virtual ~Item() = default;

    std::string getName() const { return name_; }
    std::string getDescription() const { return description_; }

    virtual ItemType getType() const = 0;
    virtual CollectResult tryCollect(Hero& hero) = 0;
    virtual bool replaceSlot(Hero& hero, size_t index) = 0;
};