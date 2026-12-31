#pragma once

#include "world/IFloorGenerator.hpp"

#include <random>
#include <vector>

class RandomFloorGenerator : public IFloorGenerator {
private:
    std::mt19937 rng_;

    std::vector<Position> generateLayout(int gridW, int gridH, Position startPos, int targetCount);
    void populateNormalRoom(Room& room, int floorNumber, ILootFactory& lootFactory);
    void populateBossRoom(Room& room, int floorNumber);

public:
    RandomFloorGenerator() : rng_(std::random_device{}()) {}
    explicit RandomFloorGenerator(unsigned int seed) : rng_(seed) {} // seed for tests

    DungeonFloor generate(int floorNumber, ILootFactory& lootFactory) override;
};
