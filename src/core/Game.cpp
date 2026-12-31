#include "core/Game.hpp"
#include "ui/ColorPalette.hpp"
#include "ui/RoomRenderer.hpp"
#include "core/CombatSystem.hpp"

#include <iostream>

Game::Game(std::unique_ptr<ILootFactory> lootFactory, std::unique_ptr<IFloorGenerator> floorGenerator)
    // 4:3 / cant resize / add reize option later
    : floorGenerator_(std::move(floorGenerator)),
      window_(sf::VideoMode(static_cast<unsigned int>(BASE_WIDTH), static_cast<unsigned int>(BASE_HEIGHT)),
              "Rougelike", sf::Style::Titlebar | sf::Style::Close),
      view_(sf::FloatRect(0.f, 0.f, BASE_WIDTH, BASE_HEIGHT)),
      lootFactory_(std::move(lootFactory)), roomRenderer_(assets_) {
    window_.setFramerateLimit(60);
    window_.setView(view_);
    loadAssets();
    resetGame(); // new game
}

void Game::run() {
    while (window_.isOpen()) {
        processEvents();

        float dt = std::min(frameClock_.restart().asSeconds(), 0.05f);
        update(dt);

        render();
    }
}

void Game::resetGame() {
    // Reset game state and hero position
    hero_ = std::make_unique<Hero>("Hero");
    hero_->setPosition(6, 4);            // Reset to initial position
    activeBattle_.reset();               // Clear any active battle
    gameState_ = GameState::Exploration; // Set game state to exploration
    pendingItem_.reset();                // reset pending items

    currentFloor_ = 1;
    floor_ = floorGenerator_->generate(currentFloor_, *lootFactory_);

    while (!itemQueue_.empty()) {
        itemQueue_.pop();
    }

    statusMessage_.clear();
    clearHeldKeys();
}

void Game::handleExplorationInput(sf::Keyboard::Key key) {
    if (!statusMessage_.empty()) {
        if (key == sf::Keyboard::Enter) {
            statusMessage_.clear();
        }
        return;
    }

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

    if (nextX == pos.x && nextY == pos.y) return;

    Room& currentRoom = floor_.getCurrentRoom();
    if (!currentRoom.canMoveTo(nextX, nextY)) return;

    Enemy* enemy = currentRoom.getEnemyAt(nextX, nextY);
    if (enemy != nullptr) {
        activeBattle_ = std::make_unique<CombatSystem>(*hero_, *enemy);
        gameState_ = GameState::Combat;
        return;
    }

    Chest* chest = currentRoom.getChestAt(nextX, nextY);
    if (chest != nullptr) {
        if (!chest->isOpened()) offerItem(chest->open());
        return;
    }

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

    if (currentRoom.getTile(nextX, nextY).getType() == TileType::Stairs) {
        if (currentFloor_ < MAX_FLOORS) {
            ++currentFloor_;
            floor_ = floorGenerator_->generate(currentFloor_, *lootFactory_);
            hero_->setPosition(6, 4);
            statusMessage_ = "Entered another floor...";

            return;
        } else {
            gameState_ = GameState::Victory;
            return;
        }
    }

    for (const auto& enemy : floor_.getCurrentRoom().getEnemies()) {
        if (enemy->isAlive() && enemy->canSeeHero(hero_->getPosition())) {
            activeBattle_ = std::make_unique<CombatSystem>(*hero_, *enemy);
            gameState_ = GameState::Combat;

            break; // Exit the loop after the first battle
        }
    }
}

void Game::handleCombatInput(sf::Keyboard::Key key) {
    if (!activeBattle_) return; // No active battle

    if (!activeBattle_->isActive()) {
        if (key == sf::Keyboard::Enter) {
            bool won = !activeBattle_->getEnemy().isAlive(); // only if won (run doesnt count)
            int levelsGained = activeBattle_->getLevelsGained();
            bool relicDrop = activeBattle_->getEnemy().dropsRelic();

            activeBattle_.reset(); // End of the battle
            gameState_ = GameState::Exploration;

            if (won) {
                offerItem(lootFactory_->createEnemyDrop(relicDrop));

                // create stairs to next floor after defeating boss
                Room& room = floor_.getCurrentRoom();
                if (room.getRoomType() == RoomType::Boss && room.isCleared()) {
                    room.setTileType(room.getWidth() / 2, room.getHeight() / 2, TileType::Stairs);
                }
            }
        }
        return;
    }

    if (activeBattle_->getPhase() != CombatPhase::PlayerTurn) return;

    switch (activeBattle_->getMenuState()) {
        case CombatMenuState::Main:
            switch (key) {
                case sf::Keyboard::Num1:
                    // add combat here
                    activeBattle_->attack();
                    break;
                case sf::Keyboard::Num2:
                    activeBattle_->setMenuState(CombatMenuState::InventorySelect);
                    break;
                case sf::Keyboard::Num3:
                    activeBattle_->run();
                    break;
                default:
                    break;
            }
            break;

        case CombatMenuState::InventorySelect:
            switch (key) {
                case sf::Keyboard::Num1:
                    activeBattle_->useConsumable(0);
                    break;
                case sf::Keyboard::Num2:
                    activeBattle_->useConsumable(1);
                    break;
                case sf::Keyboard::Num3:
                    activeBattle_->useConsumable(2);
                    break;
                case sf::Keyboard::Num4:
                    activeBattle_->useConsumable(3);
                    break;
                case sf::Keyboard::BackSpace:
                    activeBattle_->setMenuState(CombatMenuState::Main);
                    break;
                default:
                    break;
            }
            break;
    }

    if (!activeBattle_->isActive() && !hero_->isAlive()) {
        activeBattle_.reset();
        gameState_ = GameState::GameOver;
    }
}

void Game::handleGameOverInput(sf::Keyboard::Key key) {
    switch (key) {
        case sf::Keyboard::R:
            // Restart the game
            resetGame();
            break;
        case sf::Keyboard::Q:
            // Quit the game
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

        else if (event.type == sf::Event::Resized) {
            updateView(event.size.width, event.size.height);
        }

        else if (event.type == sf::Event::LostFocus) {
            clearHeldKeys();
        }

        else if (event.type == sf::Event::KeyReleased) {
            updateHeldKeys(event.key.code, false);
        }

        else if (event.type == sf::Event::KeyPressed) {
            updateHeldKeys(event.key.code, true);

            switch (gameState_) {
                case GameState::Exploration:
                    handleExplorationInput(event.key.code);
                    break;
                case GameState::Combat:
                    handleCombatInput(event.key.code);
                    break;
                case GameState::ItemSwap:
                    handleItemSwapInput(event.key.code);
                    break;
                case GameState::GameOver:
                    handleGameOverInput(event.key.code);
                    break;
                case GameState::Victory:
                    handleGameOverInput(event.key.code);
                    break;
            }
        }
    }
}

void Game::updateView(unsigned int width, unsigned int height) {
    if (width == 0 || height == 0) return;

    const float windowRatio = static_cast<float>(width) / static_cast<float>(height);
    const float viewRatio = BASE_WIDTH / BASE_HEIGHT;

    float sizeX = 1.f;
    float sizeY = 1.f;
    float posX = 0.f;
    float posY = 0.f;

    if (windowRatio > viewRatio) {
        sizeX = viewRatio / windowRatio;
        posX = (1.f - sizeX) / 2.f;
    } else {
        sizeY = windowRatio / viewRatio;
        posY = (1.f - sizeY) / 2.f;
    }

    view_.setViewport(sf::FloatRect(posX, posY, sizeX, sizeY));
    window_.setView(view_);
}

void Game::updateHeldKeys(sf::Keyboard::Key key, bool pressed) {
    switch (key) {
        case sf::Keyboard::W:
            heldW_ = pressed;
            break;
        case sf::Keyboard::A:
            heldA_ = pressed;
            break;
        case sf::Keyboard::S:
            heldS_ = pressed;
            break;
        case sf::Keyboard::D:
            heldD_ = pressed;
            break;
        default:
            break;
    }
}

void Game::clearHeldKeys() {
    heldW_ = false;
    heldA_ = false;
    heldS_ = false;
    heldD_ = false;
}

void Game::update(float dt) {
    if (gameState_ == GameState::Combat && activeBattle_) {
        Vec2 move{0.f, 0.f};

        if (heldW_) move.y -= 1.f;
        if (heldA_) move.x -= 1.f;
        if (heldS_) move.y += 1.f;
        if (heldD_) move.x += 1.f;

        activeBattle_->update(dt, move);

        if (!activeBattle_->isActive() && !hero_->isAlive()) {
            gameState_ = GameState::GameOver;
            activeBattle_.reset();
        }
    }
}

void Game::render() {
    window_.clear(Palette::Void);

    switch (gameState_) {
        case GameState::Exploration: {
            roomRenderer_.render(window_, floor_.getCurrentRoom(), *hero_);
            sf::Vector2f heroTilePos = RoomRenderer::getTileScreenPosition(window_, floor_.getCurrentRoom(), hero_->getPosition());
            sf::Vector2f popupAnchor(heroTilePos.x + RoomRenderer::TILE_SIZE / 2.f,
                                     heroTilePos.y + RoomRenderer::TILE_SIZE);
            hudRenderer_.render(window_, *hero_, statusMessage_, popupAnchor);
            break;
        }
        case GameState::Combat:
            if (activeBattle_) {
                combatRenderer_.render(window_, *activeBattle_);
            }
            break;
        case GameState::ItemSwap:
            if (pendingItem_) {
                itemSwapRenderer_.render(window_, *hero_, *pendingItem_, pendingSwapType_);
            }
            break;
        case GameState::GameOver:
            combatRenderer_.renderGameOver(window_);
            break;
        case GameState::Victory:
            combatRenderer_.renderVictory(window_);
            break;
    }

    window_.display();
}

// loot methods

void Game::offerItem(std::unique_ptr<Item> item) {
    if (!item) return;

    itemQueue_.push(std::move(item));

    if (gameState_ != GameState::ItemSwap) processNextItem();
}

void Game::processNextItem() {
    while (!itemQueue_.empty()) {
        auto item = std::move(itemQueue_.front()); // grabs firts item in queue
        itemQueue_.pop();

        CollectResult result = item->tryCollect(*hero_);

        if (result != CollectResult::Collected && result != CollectResult::Failed) {
            pendingItem_ = std::move(item);
            pendingSwapType_ = result;
            gameState_ = GameState::ItemSwap;
            return;
        }

        if (result == CollectResult::Collected) {
            statusMessage_ += "Obtained: " + item->getName() + "!\n";
        }
    }

    gameState_ = GameState::Exploration; // if queue is empty
}

void Game::handleItemSwapInput(sf::Keyboard::Key key) {
    if (!pendingItem_) return;

    switch (key) {
        case sf::Keyboard::Num1:
            if (pendingItem_->replaceSlot(*hero_, 0)) {
                statusMessage_ += "Equipped: " + pendingItem_->getName() + "!\n";
                pendingItem_.reset();
                processNextItem();
            }
            break;

        case sf::Keyboard::Num2:
            if (pendingItem_->replaceSlot(*hero_, 1)) {
                statusMessage_ += "Equipped: " + pendingItem_->getName() + "!\n";
                pendingItem_.reset();
                processNextItem();
            }
            break;

        case sf::Keyboard::Num3:
            if (pendingItem_->replaceSlot(*hero_, 2)) {
                statusMessage_ += "Equipped: " + pendingItem_->getName() + "!\n";
                pendingItem_.reset();
                processNextItem();
            }
            break;

        case sf::Keyboard::Num4:
            if (pendingItem_->replaceSlot(*hero_, 3)) {
                statusMessage_ += "Equipped: " + pendingItem_->getName() + "!\n";
                pendingItem_.reset();
                processNextItem();
            }
            break;

        case sf::Keyboard::BackSpace: // discard item
            pendingItem_.reset();
            processNextItem();
            break;

        default:
            break;
    }
}

// assets
void Game::loadAssets() {
    assets_.loadTexture("floor", "assets/textures/floor.png");
    assets_.loadTexture("wall", "assets/textures/wall.png");
    assets_.loadTexture("door", "assets/textures/door.png");
    assets_.loadTexture("hero", "assets/textures/dys.png");
    assets_.loadTexture("chest_closed", "assets/textures/chest_closed.png");
    assets_.loadTexture("chest_open", "assets/textures/chest_open.png");
    assets_.loadTexture("enemy", "assets/textures/enemy.png");
}
