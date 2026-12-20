#include "items/AbilityScroll.hpp"
#include "entities/Hero.hpp"

CollectResult AbilityScroll::tryCollect(Hero& hero) {
    if (!ability_) return CollectResult::Failed;

    if (!hero.hasFreeAbilitySlot()) return CollectResult::NeedsAbilitySwap;

    hero.addAbility(std::move(ability_)); // only if slot is empty or swap
    return CollectResult::Collected;
}

bool AbilityScroll::replaceSlot(Hero& hero, size_t index) {
    if (!ability_ || index == 0 || index >= hero.getAbilities().size()) return false;

    return hero.replaceAbility(index, std::move(ability_));
}