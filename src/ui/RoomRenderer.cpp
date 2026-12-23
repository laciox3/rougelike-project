#include "ui/RoomRenderer.hpp"

sf::Vector2f RoomRenderer::getTileScreenPosition(const sf::RenderWindow& window, const Room& room, Position pos) {
    const float roomPixelW = room.getWidth() * TILE_SIZE;
    const float roomPixelH = room.getHeight() * TILE_SIZE;
    const float offsetX = (static_cast<float>(window.getSize().x) - roomPixelW) / 2.f;
    const float offsetY = TOP_BAR_HEIGHT + ((static_cast<float>(window.getSize().y) - TOP_BAR_HEIGHT) - roomPixelH) / 2.f;
    return {offsetX + pos.x * TILE_SIZE, offsetY + pos.y * TILE_SIZE};
}

void RoomRenderer::render(sf::RenderWindow& window, const Room& room, const Hero& hero) {
    const float tileSize = TILE_SIZE; // Size of each tile in pixels
    const sf::Vector2f origin = getTileScreenPosition(window, room, Position{0, 0});
    const float offsetX = origin.x;
    const float offsetY = origin.y;

    // room drawing

    for (int y = 0; y < room.getHeight(); ++y) {
        for (int x = 0; x < room.getWidth(); ++x) {
            sf::RectangleShape tileShape(sf::Vector2f(tileSize - 2.f, tileSize - 2.f));
            tileShape.setOutlineThickness(2.0);
            tileShape.setOutlineColor(sf::Color::Black);
            tileShape.setPosition(offsetX + x * tileSize, offsetY + y * tileSize);

            const Tile& tile = room.getTile(x, y);
            switch (tile.getType()) {
                case TileType::Floor:
                    tileShape.setFillColor(sf::Color(70, 75, 85)); // Dark gray for floor
                    break;
                case TileType::Wall:
                    tileShape.setFillColor(sf::Color(40, 44, 52)); // Darker gray for walls
                    break;
                case TileType::DangerZone:
                    tileShape.setFillColor(sf::Color(150, 55, 55)); // Red for danger zones
                    break;
                case TileType::SpikeTrap:
                    tileShape.setFillColor(sf::Color(115, 75, 130)); // Purple for spike traps
                    break;
                case TileType::Door:
                    tileShape.setFillColor(sf::Color(101, 67, 33)); // Brown for doors
                    break;
            }
            window.draw(tileShape);
        }
    }

    // enemy sight draw
    for (const auto& enemy : room.getEnemies()) {
        if (!enemy->isAlive()) continue;

        for (const auto& tile : enemy->getSightTiles()) {
            if (!room.canMoveTo(tile.x, tile.y)) break;

            sf::RectangleShape sightTile(sf::Vector2f(tileSize - 2.f, tileSize - 2.f));
            sightTile.setOutlineThickness(2.0);
            sightTile.setOutlineColor(sf::Color::Black);
            sightTile.setPosition(offsetX + tile.x * tileSize, offsetY + tile.y * tileSize);
            sightTile.setFillColor(sf::Color(255, 70, 70, 75));

            window.draw(sightTile);
        }
    }
    // sf::CircleShape heroShape(tileSize / 2);
    // heroShape.setPosition(heroX * tileSize, heroY * tileSize);
    // heroShape.setFillColor(sf::Color(255, 255, 0)); // Dark green for the hero
    // window.draw(heroShape);

    // hero drawing

    // Delete it later >:(
    // vibecoded by gemini
    Position pos = hero.getPosition();
    float px = offsetX + pos.x * tileSize;
    float py = offsetY + pos.y * tileSize;
    sf::Color yellowColor(255, 220, 30);

    sf::CircleShape heroShape((tileSize - 2.f) / 2.f);
    heroShape.setPosition(px, py);
    heroShape.setFillColor(yellowColor);
    heroShape.setOutlineThickness(-2.5f);
    heroShape.setOutlineColor(sf::Color::Black);
    window.draw(heroShape);

    sf::CircleShape smile(tileSize * 0.24f);
    smile.setPosition(px + tileSize * 0.24f, py + tileSize * 0.34f);
    smile.setFillColor(sf::Color::Black);
    window.draw(smile);

    sf::CircleShape smileCover(tileSize * 0.24f);
    smileCover.setPosition(px + tileSize * 0.24f, py + tileSize * 0.26f);
    smileCover.setFillColor(yellowColor);
    window.draw(smileCover);

    sf::CircleShape eye(tileSize * 0.065f);
    eye.setFillColor(sf::Color::Black);

    eye.setPosition(px + tileSize * 0.27f, py + tileSize * 0.26f); // Lewe oko
    window.draw(eye);

    eye.setPosition(px + tileSize * 0.56f, py + tileSize * 0.26f); // Prawe oko
    window.draw(eye);

    // enemy drawing

    for (const auto& enemy : room.getEnemies()) {
        if (!enemy->isAlive()) continue;

        Position enemyPos = enemy->getPosition();

        sf::CircleShape enemyShape((tileSize - 2.f) / 2.f);
        enemyShape.setPosition(offsetX + enemyPos.x * tileSize, offsetY + enemyPos.y * tileSize);
        enemyShape.setFillColor(sf::Color(255, 100, 100)); // Red
        enemyShape.setOutlineThickness(-2.f);
        enemyShape.setOutlineColor(sf::Color::Black);
        window.draw(enemyShape);
    }

    for (const auto& chest : room.getChests()) {
        sf::RectangleShape chestShape(sf::Vector2f(tileSize - 2.f, tileSize - 2.f));
        chestShape.setPosition(offsetX + chest.getPosition().x * tileSize, offsetY + chest.getPosition().y * tileSize);

        if (!chest.isOpened())
            chestShape.setFillColor(sf::Color(220, 175, 45)); // gold if not opened
        else
            chestShape.setFillColor(sf::Color(90, 75, 60)); // grey if opened

        chestShape.setOutlineThickness(-2.f);
        chestShape.setOutlineColor(sf::Color::Black);
        window.draw(chestShape);
    }
}
