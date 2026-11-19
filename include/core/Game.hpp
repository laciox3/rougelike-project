#pragma once

#include <SFML/Graphics.hpp>
#include "ui/RoomRenderer.hpp"
#include "world/DungeonFloor.hpp"

class Game {
    private:
        sf::RenderWindow window_;

        DungeonFloor floor_;
        RoomRenderer roomRenderer_;

        // To change!!!!!!!
        // Posiiton should be stored in Character class
        int heroX_ = 6; // Initial hero position (x-coordinate)
        int heroY_ = 4; // Initial hero position (y-coordinate)

        void processEvents();
        void update();
        void render();

    public:
        Game();
        void run();



};