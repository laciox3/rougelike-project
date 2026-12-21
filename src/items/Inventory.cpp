#include "items/Inventory.hpp"

// consumable methods
bool Inventory::hasFreeConsumableSlot() const {
    return consumables_.size() < MAX_CONSUMABLES;
}

bool Inventory::addConsumable(std::unique_ptr<Consumable> consumable) {
    if (!hasFreeConsumableSlot() || !consumable) return false;

    consumables_.push_back(std::move(consumable));
    return true;
}

const std::vector<std::unique_ptr<Consumable>>& Inventory::getConsumables() const {
    return consumables_;
}

Consumable* Inventory::getConsumable(size_t index) {
    if (index >= consumables_.size()) return nullptr;

    return consumables_[index].get();
}

bool Inventory::removeConsumable(size_t index) {
    if (index >= consumables_.size()) return false;

    consumables_.erase(consumables_.begin() + index);
    return true;
}

bool Inventory::replaceConsumable(size_t index, std::unique_ptr<Consumable> consumable) {
    if (index >= consumables_.size() || !consumable) return false;

    consumables_[index] = std::move(consumable);
    return true;
}

// relic methods
bool Inventory::hasFreeRelicSlot() const {
    return relics_.size() < MAX_RELICS;
}

bool Inventory::addRelic(std::unique_ptr<Relic> relic) {
    if (!hasFreeRelicSlot() || !relic) return false;

    relics_.push_back(std::move(relic));
    return true;
}
bool Inventory::replaceRelic(size_t index, std::unique_ptr<Relic> relic) {
    if (index >= relics_.size() || !relic) return false;

    relics_[index] = std::move(relic);
    return true;
}

const std::vector<std::unique_ptr<Relic>>& Inventory::getRelics() const {
    return relics_;
}

Relic* Inventory::getRelic(size_t index) {
    if (index >= relics_.size()) return nullptr;

    return relics_[index].get();
}

Stats Inventory::getTotalRelicBonus() const {
    Stats stats;
    for (const auto& relic : relics_) {
        stats.attack += relic->getBonusStats().attack;
        stats.maxHp += relic->getBonusStats().maxHp;
        stats.defense += relic->getBonusStats().defense;
        stats.speed += relic->getBonusStats().speed;
    }

    return stats;
}
