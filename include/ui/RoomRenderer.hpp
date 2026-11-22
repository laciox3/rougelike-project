#pragma once

#include <SFML/Graphics.hpp>
#include "world/Room.hpp"
#include "entities/Hero.hpp"

class RoomRenderer {
    public:
        void render(sf::RenderWindow& window, const Room& room, const Hero& hero);
};