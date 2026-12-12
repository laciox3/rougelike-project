#include "core/Game.hpp"
#include "ui/RoomRenderer.hpp"
#include "entities/Warrior.hpp"
#include "core/CombatSystem.hpp"

#include <iostream>

Game::Game() : window_(sf::VideoMode(1024, 768), "Rougelike") {
    window_.setFramerateLimit(60);
    resetGame(); // new game
}

void Game::run() {
    while (window_.isOpen()) {
        processEvents();
        update();
        render();
    }
}

void Game::resetGame() {
    // Reset game state and hero position
    hero_ = std::make_unique<Warrior>("Hero");
    hero_->setPosition(6, 4);            // Reset to initial position
    floor_ = DungeonFloor();             // Reset the dungeon floor
    activeBattle_.reset();               // Clear any active battle
    gameState_ = GameState::Exploration; // Set game state to exploration
}

void Game::handleExplorationInput(sf::Keyboard::Key key) {
    Position pos = hero_->getPosition();
    int nextX = pos.x;
    int nextY = pos.y;

    switch (key) {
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
        hero_->setPosition(nextX, nextY);

        if (currentRoom.getTile(nextX, nextY).getType() == TileType::Door) {
            if (nextY == 0) { // North door
                floor_.changeRoom(0, -1);
                hero_->setPosition(nextX, currentRoom.getHeight() - 2); // Move to the south side of the new room
            } else if (nextY == currentRoom.getHeight() - 1) {          // South door
                floor_.changeRoom(0, 1);
                hero_->setPosition(nextX, 1); // Move to the north side of the new room
            } else if (nextX == 0) {          // West door
                floor_.changeRoom(-1, 0);
                hero_->setPosition(currentRoom.getWidth() - 2, nextY); // Move to the east side of the new room
            } else if (nextX == currentRoom.getWidth() - 1) {          // East door
                floor_.changeRoom(1, 0);
                hero_->setPosition(1, nextY); // Move to the west side of the new room
            }
        }
    }

    for (const auto& enemy : floor_.getCurrentRoom().getEnemies()) {
        if (enemy->isAlive() && enemy->canSeeHero(hero_->getPosition())) {
            std::cout << "spotted by " << enemy->getName() << "!\n";
            activeBattle_ = std::make_unique<CombatSystem>(*hero_, *enemy);
            gameState_ = GameState::Combat;
            std::cout << "Battle started!" << "\n";
            std::cout << "1 - Attack" << "\n";
            std::cout << "2 - Inventory" << "\n";
            std::cout << "3 - Run" << "\n"
                      << "\n";

            break; // Exit the loop after the first battle
        }
    }
}

void Game::handleCombatInput(sf::Keyboard::Key key) {
    if (!activeBattle_) return; // No active battle

    switch (key) {
        case sf::Keyboard::Num1:
            activeBattle_->attack();
            break;
        case sf::Keyboard::Num2:
            activeBattle_->inventory();
            break;
        case sf::Keyboard::Num3:
            activeBattle_->run();
            break;
        default:
            break;
    }

    if (!activeBattle_->isActive()) {
        activeBattle_.reset(); // End the battle
        if (!hero_->isAlive()) {
            gameState_ = GameState::GameOver;
            std::cout << "\n"
                      << "Game Over! Press R to restart or Q to quit." << "\n"
                      << "\n";
        } else {
            gameState_ = GameState::Exploration;
            std::cout << "Battle ended!" << "\n";
        }
    }
}

void Game::handleGameOverInput(sf::Keyboard::Key key) {
    switch (key) {
        case sf::Keyboard::R:
            // Restart the game
            std::cout << "Restarting the game..." << "\n";
            // Reset game state and hero position
            resetGame();
            break;
        case sf::Keyboard::Q:
            // Quit the game
            std::cout << "Quitting the game..." << "\n";
            window_.close();
            break;
        default:
            break;
    }
}

void Game::processEvents() {
    sf::Event event;
    while (window_.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window_.close();
        }

        else if (event.type == sf::Event::KeyPressed) {
            switch (gameState_) {
                case GameState::Exploration:
                    handleExplorationInput(event.key.code);
                    break;
                case GameState::Combat:
                    handleCombatInput(event.key.code);
                    break;
                case GameState::GameOver:
                    handleGameOverInput(event.key.code);
                    break;
            }
        }
    }
}

void Game::update() {}

void Game::render() {
    window_.clear(sf::Color(30, 39, 40));

    switch (gameState_) {
        case GameState::Exploration:
            roomRenderer_.render(window_, floor_.getCurrentRoom(), *hero_);
            break;
        case GameState::Combat:
            if (activeBattle_) {
                combatRenderer_.render(window_, *activeBattle_);
            }
            break;
        case GameState::GameOver:
            combatRenderer_.renderGameOver(window_);
            break;
    }

    window_.display();
}
