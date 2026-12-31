#include "world/DungeonFloor.hpp"

#include <memory>

DungeonFloor::DungeonFloor() {
    rooms_.resize(gridHeight_);
    for (int y = 0; y < gridHeight_; ++y) {
        rooms_[y].resize(gridWidth_);
    }
}

void DungeonFloor::changeRoom(int dx, int dy) {
    Position newPos = {currentRoomPos_.x + dx, currentRoomPos_.y + dy};

    if (hasRoom(newPos.x, newPos.y)) {
        currentRoomPos_.x = newPos.x;
        currentRoomPos_.y = newPos.y;
        getCurrentRoom().setVisited(true);
    }
}

void DungeonFloor::placeRoom(int x, int y, Room room) {
    if (x < 0 || x >= gridWidth_ || y < 0 || y >= gridHeight_) return;
    if (hasRoom(x, y)) return;

    rooms_[y][x] = std::move(room);
}

bool DungeonFloor::hasRoom(int x, int y) const {
    if (x < 0 || x >= gridWidth_ || y < 0 || y >= gridHeight_) return false;

    return rooms_[y][x].has_value();
}
void DungeonFloor::setStartRoom(int x, int y) {
    if (!hasRoom(x, y)) return;

    currentRoomPos_ = {x, y};
    rooms_[y][x]->setVisited(true);
}

const Room* DungeonFloor::getRoomAt(int x, int y) const {
    if (!hasRoom(x, y)) return nullptr;

    return &rooms_[y][x].value();
}