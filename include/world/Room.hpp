#pragma once

#include "Tile.hpp"
#include <vector>

enum class Direction {
    North,
    South,
    East,
    West
};

class Room {
    private:
        int width_ = 13;
        int height_ = 9;
        std::vector<std::vector<Tile>> tiles_;

    public:
        Room();

        int getWidth() const { return width_; }
        int getHeight() const { return height_; }
        
         // Access to specific tile
        const Tile& getTile(int x, int y) const { return tiles_[y][x]; }
        
        // Check if a position is within bounds and walkable
        bool canMoveTo(int x, int y) const;
        
        void addDoor(Direction dir);
};      

