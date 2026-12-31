#pragma once

#include "world/Room.hpp"
#include "core/Position.hpp"

#include <optional>
#include <vector>

class DungeonFloor {
private:
    int gridWidth_ = 5;
    int gridHeight_ = 5;
    std::vector<std::vector<std::optional<Room>>> rooms_;
    Position currentRoomPos_ = {0, 0};

public:
    DungeonFloor();

    // getters
    int getGridWidth() const { return gridWidth_; }
    int getGridHeight() const { return gridHeight_; }
    Position getCurrentRoomPos() const { return currentRoomPos_; }
    const Room* getRoomAt(int x, int y) const;

    const Room& getCurrentRoom() const { return rooms_[currentRoomPos_.y][currentRoomPos_.x].value(); }

    // opening chests modifies chests object inside room
    Room& getCurrentRoom() { return rooms_[currentRoomPos_.y][currentRoomPos_.x].value(); }

    void changeRoom(int dx, int dy);
    void placeRoom(int x, int y, Room room);
    bool hasRoom(int x, int y) const;
    void setStartRoom(int x, int y);
};
