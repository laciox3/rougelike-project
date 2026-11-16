#pragma once

#include "Tile.hpp"
#include <vector>

class Room {
    private:
        int width_ = 15;
        int height_ = 11;
        std::vector<std::vector<Tile>> tiles_;

    public:
        Room();

        int getWidth() const { return width_; }
        int getHeight() const { return height_; }
        
         // Access to specific tile
        const Tile& getTile(int x, int y) const { return tiles_[y][x]; }
        
        // Check if a position is within bounds and walkable
        bool canMoveTo(int x, int y) const;
};      