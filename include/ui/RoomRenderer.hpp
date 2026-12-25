#pragma once

#include <SFML/Graphics.hpp>
#include "world/Room.hpp"
#include "entities/Hero.hpp"
#include "core/AssetManager.hpp"

class RoomRenderer {
private:
    const AssetManager& assets_;

public:
    explicit RoomRenderer(const AssetManager& assets);

    static constexpr float TILE_SIZE = 64.f;
    static constexpr float TOP_BAR_HEIGHT = 80.f;

    static sf::Vector2f getTileScreenPosition(const sf::RenderWindow& window, const Room& room, Position pos);

    void render(sf::RenderWindow& window, const Room& room, const Hero& hero);

    void drawSprite(sf::RenderWindow& window, const std::string& textureId, float x, float y) const;
};
