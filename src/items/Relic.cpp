#include "items/Relic.hpp"
#include "entities/Hero.hpp"

CollectResult Relic::tryCollect(Hero& hero) {
    if (!hero.hasFreeRelicSlot()) return CollectResult::NeedsRelicSwap;

    hero.addRelic(std::make_unique<Relic>(*this));
    return CollectResult::Collected;
}

bool Relic::replaceSlot(Hero& hero, size_t index) {
    return hero.replaceRelic(index, std::make_unique<Relic>(*this));
}