#include "ui/RoomRenderer.hpp"

void RoomRenderer::render(sf::RenderWindow& window, const Room& room, int heroX, int heroY) {
    const float tileSize = 56.f; // Size of each tile in pixels

    for (int y = 0; y < room.getHeight(); ++y) {
        for (int x = 0; x < room.getWidth(); ++x) {
            sf::RectangleShape tileShape(sf::Vector2f(tileSize - 2.f, tileSize - 2.f));
            tileShape.setPosition(x * tileSize, y * tileSize);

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
                    tileShape.setFillColor(sf::Color(140, 90, 50)); // Brown for doors
                    break;
            }
            window.draw(tileShape);
        }
    }
    sf::CircleShape heroShape(tileSize / 2);
    heroShape.setPosition(heroX * tileSize, heroY * tileSize);  
    heroShape.setFillColor(sf::Color(34, 139, 34)); // Dark green for the hero 
    window.draw(heroShape);
}