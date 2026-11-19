#include "core/Game.hpp"
#include "ui/RoomRenderer.hpp"

Game::Game() : window_(sf::VideoMode(1024, 768), "Rougelike") {
        window_.setFramerateLimit(60);
        }
        
void Game::run() {
    while (window_.isOpen()) {
        processEvents();
        update();
        render();
    }
}   

void Game::processEvents() {
    sf::Event event;
    while (window_.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window_.close();
        }
        else if (event.type == sf::Event::KeyPressed) {

            int nextX = heroX_;
            int nextY = heroY_;

            switch (event.key.code) {
                case sf::Keyboard::W:
                    nextY -= 1; // Move up
                    break;
                case sf::Keyboard::A:
                    nextX -= 1; // Move left
                    break;
                case sf::Keyboard::S:
                    nextY += 1; // Move down
                    break;
                case sf::Keyboard::D:
                    nextX += 1; // Move right
                    break;

                default:
                    break;
            }
            const Room& currentRoom = floor_.getCurrentRoom();
            if (currentRoom.canMoveTo(nextX, nextY)) {
                heroX_ = nextX;
                heroY_ = nextY;

                if (currentRoom.getTile(heroX_, heroY_).getType() == TileType::Door) {
                    if (heroY_ == 0) { // North door
                        floor_.changeRoom(0, -1);
                        heroY_ = currentRoom.getHeight() - 2; // Move to the south side of the new room
                    } else if (heroY_ == currentRoom.getHeight() - 1) { // South door
                        floor_.changeRoom(0, 1);
                        heroY_ = 1; // Move to the north side of the new room
                    } else if (heroX_ == 0) { // West door
                        floor_.changeRoom(-1, 0);
                        heroX_ = currentRoom.getWidth() - 2; // Move to the east side of the new room
                    } else if (heroX_ == currentRoom.getWidth() - 1) { // East door
                        floor_.changeRoom(1, 0);
                        heroX_ = 1; // Move to the west side of the new room
                    }
                }

            }
        }
    }
}

void Game::update() {}

void Game::render() {
    window_.clear(sf::Color(30, 39, 40));
    roomRenderer_.render(window_, floor_.getCurrentRoom(), heroX_, heroY_);
    window_.display();
}

