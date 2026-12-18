#pragma once

#include "items/Item.hpp"
#include "core/Stats.hpp"

class Relic : public Item {
protected:
    Stats bonusStats_;

public:
    Relic(const std::string& name, const std::string& description, const Stats& stats)
        : Item(name, description), bonusStats_(stats) {}

    const Stats& getBonusStats() const { return bonusStats_; }
};