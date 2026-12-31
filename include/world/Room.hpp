#pragma once

#include "Tile.hpp"
#include "core/Position.hpp"
#include "entities/Enemy.hpp"
#include "world/Chest.hpp"

#include <vector>
#include <memory>

enum class RoomType {
    Start,
    Normal,
    Treasure,
    Boss
};

class Room {
private:
    int width_ = 13;
    int height_ = 9;
    // tiles mesh
    std::vector<std::vector<Tile>> tiles_;

    // enemies container
    std::vector<std::unique_ptr<Enemy>> enemies_;

    // chsets
    std::vector<Chest> chests_;

    RoomType type_ = RoomType::Normal;
    bool visited_ = false;

public:
    Room(RoomType type = RoomType::Normal);

    int getWidth() const { return width_; }
    int getHeight() const { return height_; }

    // getters
    const Tile& getTile(int x, int y) const { return tiles_[y][x]; }
    RoomType getRoomType() const { return type_; }
    bool isVisited() const { return visited_; }

    // setters
    void setTileType(int x, int y, TileType type);
    void setVisited(bool visited);

    // true if room is cleared (no enemies)
    bool isCleared() const;

    // Check if a position is within bounds and walkable
    bool canMoveTo(int x, int y) const;

    void addDoor(Direction dir);

    // add enemy to vector
    void addEnemy(std::unique_ptr<Enemy> enemy) { enemies_.push_back(std::move(enemy)); }

    // reference for RoomRenderer and Game
    const std::vector<std::unique_ptr<Enemy>>& getEnemies() const { return enemies_; }

    // check enemy colision
    Enemy* getEnemyAt(int x, int y) const;

    // chest methods
    void addChest(Position pos, std::unique_ptr<Item> loot);
    const std::vector<Chest>& getChests() const { return chests_; }
    Chest* getChestAt(int x, int y);
};
