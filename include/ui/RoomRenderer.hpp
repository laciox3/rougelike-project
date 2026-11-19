#pragma once

#include <SFML/Graphics.hpp>
#include "world/Room.hpp"

class RoomRenderer {
    public:
        void render(sf::RenderWindow& window, const Room& room, int heroX, int heroY);
};