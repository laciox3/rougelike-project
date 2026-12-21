#pragma once

#include "items/Item.hpp"
#include "core/Position.hpp"

#include <memory>

class Chest {
private:
    Position pos_;
    std::unique_ptr<Item> loot_;
    bool opened_ = false;

public:
    Chest(Position pos, std::unique_ptr<Item> loot) : pos_(pos), loot_(std::move(loot)) {}

    Position getPosition() const { return pos_; }
    bool isOpened() const { return opened_; }

    std::unique_ptr<Item> open() {
        if (opened_) return nullptr;
        opened_ = true;
        return std::move(loot_);
    }
};