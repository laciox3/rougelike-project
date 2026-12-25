#include "entities/Enemy.hpp"

bool Enemy::canSeeHero(Position heroPos) const {
    for (const Position& tile : getSightTiles()) {
        if (tile.x == heroPos.x && tile.y == heroPos.y) return true;
    }

    return false;
}

std::vector<Position> Enemy::getSightTiles() const {
    // step into facing direction
    int dx = 0;
    int dy = 0;

    switch (facingDir_) {
        case Direction::North:
            dx = 0;
            dy = -1;
            break;
        case Direction::South:
            dx = 0;
            dy = 1;
            break;
        case Direction::East:
            dx = 1;
            dy = 0;
            break;
        case Direction::West:
            dx = -1;
            dy = 0;
            break;
    }

    std::vector<Position> tiles;

    for (int step = 1; step <= sightRange_; ++step) {
        tiles.push_back(Position{roomPos_.x + dx * step, roomPos_.y + dy * step});
    }

    return tiles;
}