#include "items/RandomLootFactory.hpp"
#include "items/AbilityScroll.hpp"
#include "items/Abilities.hpp"
#include "items/Relics.hpp"
#include "items/Consumables.hpp"

std::unique_ptr<Item> RandomLootFactory::createRandomScroll() {
    std::uniform_int_distribution<int> dist(0, 2);
    int roll = dist(rng_);

    switch (roll) {
        case 0:
            return std::make_unique<AbilityScroll>(std::make_unique<Slash>());

        case 1:
            return std::make_unique<AbilityScroll>(std::make_unique<Drain>());
            break;

        case 2:
            return std::make_unique<AbilityScroll>(std::make_unique<Heal>());

        default:
            return std::make_unique<AbilityScroll>(std::make_unique<Slash>());
    }
}
std::unique_ptr<Item> RandomLootFactory::createRandomRelic() {
    std::uniform_int_distribution<int> dist(0, 3);
    int roll = dist(rng_);

    switch (roll) {
        case 0:
            return std::make_unique<IronRing>();

        case 1:
            return std::make_unique<SwiftBoots>();

        case 2:
            return std::make_unique<BerserkerFang>();

        case 3:
            return std::make_unique<RubyHeart>();

        default:
            return std::make_unique<IronRing>();
    }
}

std::unique_ptr<Item> RandomLootFactory::createRandomConsumable() {
    std::uniform_int_distribution<int> dist(0, 99);
    int roll = dist(rng_);

    if (roll < 75)
        return std::make_unique<HealthPotion>();
    else
        return std::make_unique<Ether>();
}