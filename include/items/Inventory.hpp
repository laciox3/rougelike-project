#pragma once

#include "items/Consumable.hpp"
#include "items/Relic.hpp"

#include <vector>
#include <memory>

class Inventory {
private:
    std::vector<std::unique_ptr<Consumable>> consumables_;
    static constexpr size_t MAX_CONSUMABLES = 4;
    std::vector<std::unique_ptr<Relic>> relics_;
    static constexpr size_t MAX_RELICS = 4;

public:
    Inventory() = default;

    // consumable methods
    bool hasFreeConsumableSlot() const;
    bool addConsumable(std::unique_ptr<Consumable> consumable);
    const std::vector<std::unique_ptr<Consumable>>& getConsumables() const;
    Consumable* getConsumable(size_t index);
    bool removeConsumable(size_t index);
    bool replaceConsumable(size_t index, std::unique_ptr<Consumable> consumable);

    // relic methods
    bool hasFreeRelicSlot() const;
    bool addRelic(std::unique_ptr<Relic> relic);
    bool replaceRelic(size_t index, std::unique_ptr<Relic> relic);
    const std::vector<std::unique_ptr<Relic>>& getRelics() const;
    Relic* getRelic(size_t index);
    Stats getTotalRelicBonus() const;
};