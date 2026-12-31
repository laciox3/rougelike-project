#pragma once

#include <SFML/Graphics.hpp>
#include "ui/RoomRenderer.hpp"
#include "world/DungeonFloor.hpp"
#include "entities/Hero.hpp"
#include "core/CombatSystem.hpp"
#include "ui/CombatRenderer.hpp"
#include "items/ILootFactory.hpp"
#include "ui/ItemSwapRenderer.hpp"
#include "ui/HudRenderer.hpp"
#include "core/AssetManager.hpp"
#include "world/IFloorGenerator.hpp"

#include <memory>
#include <queue>

enum class GameState {
    Exploration,
    Combat,
    GameOver,
    ItemSwap,
    Victory
};

class Game {
private:
    static constexpr float BASE_WIDTH = 1024.f;
    static constexpr float BASE_HEIGHT = 768.f;

    sf::RenderWindow window_;
    sf::View view_;
    GameState gameState_ = GameState::Exploration;
    std::unique_ptr<CombatSystem> activeBattle_;

    // assets
    AssetManager assets_;
    void loadAssets();

    DungeonFloor floor_;
    RoomRenderer roomRenderer_;
    CombatRenderer combatRenderer_;

    std::unique_ptr<Hero> hero_;

    void handleExplorationInput(sf::Keyboard::Key key);
    void handleCombatInput(sf::Keyboard::Key key);
    void handleGameOverInput(sf::Keyboard::Key key);
    void handleItemSwapInput(sf::Keyboard::Key key);

    void processEvents();
    void update(float dt);
    void render();
    void updateView(unsigned int width, unsigned int height);

    void resetGame();

    // loot management
    std::unique_ptr<ILootFactory> lootFactory_;
    ItemSwapRenderer itemSwapRenderer_;
    std::queue<std::unique_ptr<Item>> itemQueue_; // queue for pending items
    std::unique_ptr<Item> pendingItem_;
    CollectResult pendingSwapType_ = CollectResult::Collected;

    void offerItem(std::unique_ptr<Item> item);
    void processNextItem();

    // hud
    std::string statusMessage_;
    HudRenderer hudRenderer_;

    // clock & held movement keys for real-time dodge phase
    sf::Clock frameClock_;
    bool heldW_ = false;
    bool heldA_ = false;
    bool heldS_ = false;
    bool heldD_ = false;
    void updateHeldKeys(sf::Keyboard::Key key, bool pressed);
    void clearHeldKeys();

    // floor generation
    std::unique_ptr<IFloorGenerator> floorGenerator_;
    int currentFloor_ = 1;
    static constexpr int MAX_FLOORS = 3;

public:
    explicit Game(std::unique_ptr<ILootFactory> lootFactory, std::unique_ptr<IFloorGenerator> floorGenerator);
    void run();
};