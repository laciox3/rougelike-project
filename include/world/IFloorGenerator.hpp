#pragma once

#include "world/DungeonFloor.hpp"
#include "items/ILootFactory.hpp"

class IFloorGenerator {
public:
    virtual ~IFloorGenerator() = default;

    virtual DungeonFloor generate(int floorNumber, ILootFactory& lootFactory) = 0;
};