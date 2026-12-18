#pragma once

#include "items/Relic.hpp"

class IronRing : public Relic {
public:
    IronRing() : Relic("Iron ring", "+10 defense", Stats{.defense = 10}) {}
};

class SwiftBoots : public Relic {
public:
    SwiftBoots() : Relic("Swift Boots", "+6 speed", Stats{.speed = 6}) {}
};

class RubyHeart : public Relic {
public:
    RubyHeart() : Relic("Ruby Heart", "+30 max HP", Stats{.maxHp = 30}) {}
};

class BerserkerFang : public Relic {
public:
    BerserkerFang() : Relic("Berserker Fang", "+8 attack, -5 defense", Stats{.attack = 8, .defense = -5}) {}
};