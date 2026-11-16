#include "world/Room.hpp"

Room::Room() : tiles_(height_, std::vector<Tile>(width_)) {
    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            if (y == 0 || y == height_ - 1 || x == 0 || x == width_ - 1) {
                tiles_[y][x].setType(TileType::Wall);
            } 
            else {
                tiles_[y][x].setType(TileType::Floor);
            }       
        }
    }
}

 bool Room::canMoveTo(int x, int y) const {
    if (x < 0 || x >= width_ || y < 0 || y >= height_) {
        return false;
    }
    return tiles_[y][x].isWalkable();
}
