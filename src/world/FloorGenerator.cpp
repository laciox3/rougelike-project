#include "world/RandomFloorGenerator.hpp"
#include "entities/Enemies.hpp"

#include <algorithm>
#include <cmath>

std::vector<Position> RandomFloorGenerator::generateLayout(int gridW, int gridH, Position startPos, int targetCount) {
    std::vector<Position> occupied = {startPos};
    const int clampedTarget = std::clamp(targetCount, 4, gridW * gridH);

    const Position directions[4] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};
    std::uniform_int_distribution<int> dirDist(0, 3);

    while (static_cast<int>(occupied.size()) < clampedTarget) {
        std::uniform_int_distribution<size_t> baseDist(0, occupied.size() - 1);
        Position base = occupied[baseDist(rng_)];

        Position dir = directions[dirDist(rng_)];
        Position next{base.x + dir.x, base.y + dir.y};

        if (next.x < 0 || next.x >= gridW || next.y < 0 || next.y >= gridH) continue;

        bool alreadyExists = false;
        for (const auto& pos : occupied) {
            if (pos.x == next.x && pos.y == next.y) {
                alreadyExists = true;
                break;
            }
        }

        if (!alreadyExists) occupied.push_back(next);
    }

    return occupied;
}

void RandomFloorGenerator::populateNormalRoom(Room& room, int floorNumber, ILootFactory& lootFactory) {
    // Safe interior bounds leaving a 1-tile buffer around all 4 doors
    std::uniform_int_distribution<int> xDist(2, room.getWidth() - 3);
    std::uniform_int_distribution<int> yDist(2, room.getHeight() - 3);
    std::uniform_int_distribution<int> dirDist(0, 3);
    std::uniform_int_distribution<int> rollDist(0, 99);

    const Direction dirs[4] = {Direction::North, Direction::South, Direction::East, Direction::West};

    // Place 0-2 spike traps
    std::uniform_int_distribution<int> trapCountDist(0, 2);
    int trapCount = trapCountDist(rng_);
    for (int i = 0; i < trapCount; ++i) {
        int tx = xDist(rng_);
        int ty = yDist(rng_);
        room.setTileType(tx, ty, TileType::SpikeTrap);
    }

    // Place 1-3 enemies depending on floor number
    int minEnemies = (floorNumber >= 2) ? 2 : 1;
    int maxEnemies = (floorNumber >= 2) ? 3 : 2;
    std::uniform_int_distribution<int> enemyCountDist(minEnemies, maxEnemies);
    int enemyCount = enemyCountDist(rng_);

    int skeletonChance = std::min(25 + floorNumber * 15, 70);

    for (int i = 0; i < enemyCount; ++i) {
        for (int attempt = 0; attempt < 15; ++attempt) {
            int ex = xDist(rng_);
            int ey = yDist(rng_);
            if (room.getEnemyAt(ex, ey) != nullptr) continue;

            Direction facing = dirs[dirDist(rng_)];
            std::unique_ptr<Enemy> enemy;
            if (rollDist(rng_) < skeletonChance) {
                enemy = std::make_unique<Skeleton>(facing);
            } else {
                enemy = std::make_unique<Goblin>(facing);
            }
            enemy->setPosition(ex, ey);
            room.addEnemy(std::move(enemy));
            break;
        }
    }

    // 25% chance for a consumable chest on a free tile
    if (rollDist(rng_) < 25) {
        for (int attempt = 0; attempt < 15; ++attempt) {
            int cx = xDist(rng_);
            int cy = yDist(rng_);
            if (room.getEnemyAt(cx, cy) != nullptr || room.getChestAt(cx, cy) != nullptr) continue;

            room.addChest(Position{cx, cy}, lootFactory.createRandomConsumable());
            break;
        }
    }
}

void RandomFloorGenerator::populateBossRoom(Room& room, int floorNumber) {
    auto boss = std::make_unique<Boss>(Direction::South);
    boss->setPosition(room.getWidth() / 2, 2);
    room.addEnemy(std::move(boss));

    if (floorNumber >= 2) {
        auto guardLeft = std::make_unique<Goblin>(Direction::East);
        guardLeft->setPosition(3, room.getHeight() / 2);
        room.addEnemy(std::move(guardLeft));
    }

    if (floorNumber >= 3) {
        auto guardRight = std::make_unique<Skeleton>(Direction::West);
        guardRight->setPosition(room.getWidth() - 4, room.getHeight() / 2);
        room.addEnemy(std::move(guardRight));
    }
}

DungeonFloor RandomFloorGenerator::generate(int floorNumber, ILootFactory& lootFactory) {
    DungeonFloor floor;
    Position startPos{floor.getGridWidth() / 2, floor.getGridHeight() / 2};
    int targetCount = std::min(7 + std::max(1, floorNumber), 14);

    std::vector<Position> occupied = generateLayout(floor.getGridWidth(), floor.getGridHeight(), startPos, targetCount);

    auto isOccupied = [&](int x, int y) {
        for (const auto& pos : occupied) {
            if (pos.x == x && pos.y == y) return true;
        }
        return false;
    };

    auto countNeighbors = [&](Position p) {
        int count = 0;
        if (isOccupied(p.x, p.y - 1)) ++count;
        if (isOccupied(p.x, p.y + 1)) ++count;
        if (isOccupied(p.x - 1, p.y)) ++count;
        if (isOccupied(p.x + 1, p.y)) ++count;
        return count;
    };

    // Pick Boss room: prefer dead-ends (1 neighbor), maximize Manhattan distance from start
    Position bossPos = occupied[1];
    int bestBossScore = -1;
    for (size_t i = 1; i < occupied.size(); ++i) {
        int dist = std::abs(occupied[i].x - startPos.x) + std::abs(occupied[i].y - startPos.y);
        int deadEndBonus = (countNeighbors(occupied[i]) == 1) ? 100 : 0;
        int score = deadEndBonus + dist;
        if (score > bestBossScore) {
            bestBossScore = score;
            bossPos = occupied[i];
        }
    }

    // Pick Treasure room: another room (prefer dead-end), different from Start and Boss
    Position treasurePos = occupied[1];
    int bestTreasureScore = -1;
    for (size_t i = 1; i < occupied.size(); ++i) {
        if (occupied[i].x == bossPos.x && occupied[i].y == bossPos.y) continue;
        int dist = std::abs(occupied[i].x - startPos.x) + std::abs(occupied[i].y - startPos.y);
        int deadEndBonus = (countNeighbors(occupied[i]) == 1) ? 100 : 0;
        int score = deadEndBonus + dist;
        if (score > bestTreasureScore) {
            bestTreasureScore = score;
            treasurePos = occupied[i];
        }
    }

    // Build and place all rooms with matching doors
    for (const auto& pos : occupied) {
        RoomType type = RoomType::Normal;
        if (pos.x == startPos.x && pos.y == startPos.y) {
            type = RoomType::Start;
        } else if (pos.x == bossPos.x && pos.y == bossPos.y) {
            type = RoomType::Boss;
        } else if (pos.x == treasurePos.x && pos.y == treasurePos.y) {
            type = RoomType::Treasure;
        }

        Room room(type);

        if (isOccupied(pos.x, pos.y - 1)) room.addDoor(Direction::North);
        if (isOccupied(pos.x, pos.y + 1)) room.addDoor(Direction::South);
        if (isOccupied(pos.x - 1, pos.y)) room.addDoor(Direction::West);
        if (isOccupied(pos.x + 1, pos.y)) room.addDoor(Direction::East);

        switch (type) {
            case RoomType::Start:
                break;
            case RoomType::Treasure:
                room.addChest(Position{room.getWidth() / 2, room.getHeight() / 2}, lootFactory.createRandomRelic());
                break;
            case RoomType::Boss:
                populateBossRoom(room, floorNumber);
                break;
            case RoomType::Normal:
                populateNormalRoom(room, floorNumber, lootFactory);
                break;
        }

        floor.placeRoom(pos.x, pos.y, std::move(room));
    }

    floor.setStartRoom(startPos.x, startPos.y);
    return floor;
}