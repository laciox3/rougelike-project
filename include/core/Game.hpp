#pragma once

#include <SFML/Graphics.hpp>
#include "ui/RoomRenderer.hpp"
#include "world/DungeonFloor.hpp"
#include "entities/Hero.hpp"
#include <memory>

class Game {
    private:
        sf::RenderWindow window_;

        DungeonFloor floor_;
        RoomRenderer roomRenderer_;

        // To change!!!!!!!
        // Posiiton should be stored in Character class
        //int heroX_ = 6; // Initial hero position (x-coordinate)
        //int heroY_ = 4; // Initial hero position (y-coordinate)

        std::unique_ptr<Hero> hero_;

        void processEvents();
        void update();
        void render();

    public:
        Game();
        void run();



};