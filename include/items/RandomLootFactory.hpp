#pragma once

#include "items/ILootFactory.hpp"

#include <random>

class RandomLootFactory : public ILootFactory {
private:
    std::mt19937 rng_;

public:
    RandomLootFactory() : rng_(std::random_device{}()) {}
    explicit RandomLootFactory(unsigned int seed) : rng_(seed) {} // constructor for testing

    std::unique_ptr<Item> createRandomScroll() override;
    std::unique_ptr<Item> createRandomRelic() override;
    std::unique_ptr<Item> createRandomConsumable() override;

    std::unique_ptr<Item> createEnemyDrop(bool dropsRelic) override;
};