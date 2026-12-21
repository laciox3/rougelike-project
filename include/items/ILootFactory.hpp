#pragma once

#include "items/Item.hpp"

#include <memory>

class ILootFactory {

public:
    virtual ~ILootFactory() = default;
    virtual std::unique_ptr<Item> createRandomScroll() = 0;
    virtual std::unique_ptr<Item> createRandomRelic() = 0;
    virtual std::unique_ptr<Item> createRandomConsumable() = 0;

    virtual std::unique_ptr<Item> createEnemyDrop(bool dropsRelic) = 0;
};