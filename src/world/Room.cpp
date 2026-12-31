#include "world/Room.hpp"

Room::Room(RoomType type)
    : type_(type), tiles_(height_, std::vector<Tile>(width_)) {
    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            if (y == 0 || y == height_ - 1 || x == 0 || x == width_ - 1) {
                tiles_[y][x].setType(TileType::Wall);
            } else {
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

void Room::addDoor(Direction dir) {
    switch (dir) {
        case Direction::North:
            tiles_[0][width_ / 2].setType(TileType::Door);
            break;
        case Direction::South:
            tiles_[height_ - 1][width_ / 2].setType(TileType::Door);
            break;
        case Direction::East:
            tiles_[height_ / 2][width_ - 1].setType(TileType::Door);
            break;
        case Direction::West:
            tiles_[height_ / 2][0].setType(TileType::Door);
            break;
    }
}

Enemy* Room::getEnemyAt(int x, int y) const {
    for (const auto& enemy : enemies_) {
        if (enemy->isAlive() && enemy->getPosition().x == x && enemy->getPosition().y == y) {
            return enemy.get();
        }
    }
    return nullptr;
}

// chest methods
void Room::addChest(Position pos, std::unique_ptr<Item> loot) {
    chests_.emplace_back(pos, std::move(loot));
}

Chest* Room::getChestAt(int x, int y) {
    for (auto& chest : chests_) {
        if (chest.getPosition().x == x && chest.getPosition().y == y) {
            return &chest;
        }
    }

    return nullptr;
}

void Room::setTileType(int x, int y, TileType type) {
    if (x < 0 || x >= width_ || y < 0 || y >= height_) return;
    tiles_[y][x].setType(type);
}

void Room::setVisited(bool visited) {
    visited_ = visited;
}

bool Room::isCleared() const {
    for (const auto& enemy : enemies_) {
        if (enemy->isAlive()) return false;
    }

    return true;
}
