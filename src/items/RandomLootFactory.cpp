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
        return std::make_unique<Ether>();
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