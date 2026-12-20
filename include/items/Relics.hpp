#pragma once

#include "items/Relic.hpp"

class IronRing : public Relic {
public:
    IronRing() : Relic("Iron ring", "+10 defense", Stats{.defense = 10}) {}
};

class SwiftBoots : public Relic {
public:
    SwiftBoots() : Relic("Swift Boots", "+10 speed", Stats{.speed = 10}) {}
};

class RubyHeart : public Relic {
public:
    RubyHeart() : Relic("Ruby Heart", "+30 max HP", Stats{.maxHp = 30}) {}
};

class BerserkerFang : public Relic {
public:
    BerserkerFang() : Relic("Berserker Fang", "+10 attack, -5 defense", Stats{.attack = 10, .defense = -5}) {}
};

class PoligonSlayer : public Relic {
public:
    PoligonSlayer() : Relic("Poligon Slayer", "+777 attack", Stats{.attack = 777}) {}
};