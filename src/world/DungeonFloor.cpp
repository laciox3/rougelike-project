#include "world/DungeonFloor.hpp"

DungeonFloor::DungeonFloor() : rooms_(gridHeight_, std::vector<Room>(gridWidth_)) {
    for (int y = 0; y < gridHeight_; ++y) {
        for (int x = 0; x < gridWidth_; ++x) {
            if (y > 0) {
                rooms_[y][x].addDoor(Direction::North);
            }
            if (y < gridHeight_ - 1) {
                rooms_[y][x].addDoor(Direction::South);
            }
            if (x > 0) {
                rooms_[y][x].addDoor(Direction::West);
            }
            if (x < gridWidth_ - 1) {
                rooms_[y][x].addDoor(Direction::East);
            }
        }
    }
}

void DungeonFloor::changeRoom(int dx, int dy) {
    int newX = currentRoomX_ + dx;
    int newY = currentRoomY_ + dy;

    if (newX >= 0 && newX < gridWidth_ && newY >= 0 && newY < gridHeight_) {
        currentRoomX_ = newX;
        currentRoomY_ = newY;
    }
}