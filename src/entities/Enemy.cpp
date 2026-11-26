#include "entities/Enemy.hpp"

bool Enemy::canSeeHero(Position heroPos) const {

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

    int checkX = 0;
    int checkY = 0;

    for (int step = 1; step <= sightRange_; step++) {
        checkX = roomPos_.x + dx * step;
        checkY = roomPos_.y + dy * step;

        if (checkX == heroPos.x && checkY == heroPos.y) {
            return true;
        }     
    }
    return false;

}