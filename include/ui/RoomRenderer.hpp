#pragma once

#include <SFML/Graphics.hpp>
#include "world/Room.hpp"
#include "entities/Hero.hpp"

class RoomRenderer {
public:
    static constexpr float TILE_SIZE = 64.f;
    static constexpr float TOP_BAR_HEIGHT = 80.f;

    static sf::Vector2f getTileScreenPosition(const sf::RenderWindow& window, const Room& room, Position pos);

    void render(sf::RenderWindow& window, const Room& room, const Hero& hero);
};
