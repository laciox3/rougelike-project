#include "world/DungeonFloor.hpp"
#include "entities/Enemies.hpp"

#include <memory>

DungeonFloor::DungeonFloor() {
    rooms_.resize(gridHeight_);
    for (int y = 0; y < gridHeight_; ++y) {
        rooms_[y].resize(gridWidth_);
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

    auto goblin = std::make_unique<Goblin>(Direction::South);
    goblin->setPosition(3, 2);
    rooms_[currentRoomY_][currentRoomX_].addEnemy(std::move(goblin));
    
}

void DungeonFloor::changeRoom(int dx, int dy) {
    int newX = currentRoomX_ + dx;
    int newY = currentRoomY_ + dy;

    if (newX >= 0 && newX < gridWidth_ && newY >= 0 && newY < gridHeight_) {
        currentRoomX_ = newX;
        currentRoomY_ = newY;
    }
}