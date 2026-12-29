#include "items/RandomLootFactory.hpp"
#include "items/Relics.hpp"
#include "items/Consumables.hpp"

std::unique_ptr<Item> RandomLootFactory::createRandomRelic() {
    std::uniform_int_distribution<int> dist(0, 99);
    int roll = dist(rng_);

    if (roll < 4)
        return std::make_unique<PoligonSlayer>();
    if (roll >= 4 && roll < 28)
        return std::make_unique<IronRing>();
    if (roll >= 28 && roll < 52)
        return std::make_unique<RubyHeart>();
    if (roll >= 52 && roll < 76)
        return std::make_unique<BerserkerFang>();

    return std::make_unique<SwiftBoots>();
}

std::unique_ptr<Item> RandomLootFactory::createRandomConsumable() {
    std::uniform_int_distribution<int> dist(0, 99);
    int roll = dist(rng_);

    if (roll < 75)
        return std::make_unique<HealthPotion>();
    else
        return std::make_unique<GreaterHealthPotion>();
}

std::unique_ptr<Item> RandomLootFactory::createEnemyDrop(bool dropsRelic) {
    // boss drops relic and enemy has chance to drop consumable
    if (dropsRelic) {
        return createRandomRelic();
    } else {
        std::uniform_int_distribution<int> dist(0, 99);
        int roll = dist(rng_);

        if (roll < 50)
            return nullptr;
        else
            return createRandomConsumable();
    }
}