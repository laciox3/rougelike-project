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
            if (room_.canMoveTo(nextX, nextY)) {
                heroX_ = nextX;
                heroY_ = nextY;
            }
        }
    }
}

void Game::update() {}

void Game::render() {
    window_.clear(sf::Color(30, 39, 40));
    roomRenderer_.render(window_, room_, heroX_, heroY_);
    window_.display();
}

