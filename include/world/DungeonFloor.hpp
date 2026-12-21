#pragma once

#include "Room.hpp"
#include <vector>

class DungeonFloor {
private:
    int gridWidth_ = 3;
    int gridHeight_ = 3;
    std::vector<std::vector<Room>> rooms_;
    int currentRoomX_ = 1;
    int currentRoomY_ = 1;

public:
    DungeonFloor();

    const Room& getCurrentRoom() const { return rooms_[currentRoomY_][currentRoomX_]; }

    // opening chests modifies chests object inside room
    Room& getCurrentRoom() { return rooms_[currentRoomY_][currentRoomX_]; }

    void changeRoom(int dx, int dy);
};
