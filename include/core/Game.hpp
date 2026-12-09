#pragma once

#include <SFML/Graphics.hpp>
#include "ui/RoomRenderer.hpp"
#include "world/DungeonFloor.hpp"
#include "entities/Hero.hpp"
#include "core/CombatSystem.hpp"

#include <memory>

enum class GameState {
    Exploration,
    Combat
};

class Game {
    private:
        sf::RenderWindow window_;
        GameState gameState_ = GameState::Exploration;
        std::unique_ptr<BattleSystem> activeBattle_;

        void handleExplorationInput(sf::Keyboard::Key key);
        void handleCombatInput(sf::Keyboard::Key key);

        DungeonFloor floor_;
        RoomRenderer roomRenderer_;

        std::unique_ptr<Hero> hero_;

        void processEvents();
        void update();
        void render();

    public:
        Game();
        void run();



};