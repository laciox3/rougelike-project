// AI generated unit tests by Antigravity

#include <gtest/gtest.h>
#include <memory>

#include "entities/Enemies.hpp"
#include "items/Relics.hpp"
#include "world/Chest.hpp"
#include "world/Tile.hpp"
#include "world/Room.hpp"
#include "world/DungeonFloor.hpp"

// ==========================================
// 1. Tile Tests
// ==========================================

TEST(TileTest, DefaultTileIsWalkableFloor) {
    Tile tile;
    EXPECT_EQ(tile.getType(), TileType::Floor);
    EXPECT_TRUE(tile.isWalkable());
}

TEST(TileTest, WallIsNotWalkable) {
    Tile tile(TileType::Wall);
    EXPECT_EQ(tile.getType(), TileType::Wall);
    EXPECT_FALSE(tile.isWalkable());
}

TEST(TileTest, SpecialTilesAreWalkable) {
    Tile tile;

    tile.setType(TileType::Door);
    EXPECT_EQ(tile.getType(), TileType::Door);
    EXPECT_TRUE(tile.isWalkable());

    tile.setType(TileType::DangerZone);
    EXPECT_EQ(tile.getType(), TileType::DangerZone);
    EXPECT_TRUE(tile.isWalkable());

    tile.setType(TileType::SpikeTrap);
    EXPECT_EQ(tile.getType(), TileType::SpikeTrap);
    EXPECT_TRUE(tile.isWalkable());
}

// ==========================================
// 2. Room Tests
// ==========================================

TEST(RoomTest, DefaultDimensionsAreCorrect) {
    Room room;
    EXPECT_EQ(room.getWidth(), 13);
    EXPECT_EQ(room.getHeight(), 9);
}

TEST(RoomTest, BordersAreWallsAndInteriorIsFloor) {
    Room room;
    int w = room.getWidth();
    int h = room.getHeight();

    // Corners should be walls and not walkable
    EXPECT_EQ(room.getTile(0, 0).getType(), TileType::Wall);
    EXPECT_EQ(room.getTile(w - 1, 0).getType(), TileType::Wall);
    EXPECT_EQ(room.getTile(0, h - 1).getType(), TileType::Wall);
    EXPECT_EQ(room.getTile(w - 1, h - 1).getType(), TileType::Wall);
    EXPECT_FALSE(room.canMoveTo(0, 0));

    // Center should be floor and walkable
    EXPECT_EQ(room.getTile(w / 2, h / 2).getType(), TileType::Floor);
    EXPECT_TRUE(room.canMoveTo(w / 2, h / 2));
}

TEST(RoomTest, OutOfBoundsPositionsAreNotWalkable) {
    Room room;
    int w = room.getWidth();
    int h = room.getHeight();

    EXPECT_FALSE(room.canMoveTo(-1, 5));
    EXPECT_FALSE(room.canMoveTo(5, -1));
    EXPECT_FALSE(room.canMoveTo(w, 5));
    EXPECT_FALSE(room.canMoveTo(5, h));
}

TEST(RoomTest, AddDoorPlacesWalkableDoorsOnCorrectWalls) {
    Room room;
    int midX = room.getWidth() / 2;
    int midY = room.getHeight() / 2;
    int maxX = room.getWidth() - 1;
    int maxY = room.getHeight() - 1;

    // Before adding doors, wall centers are blocked
    EXPECT_FALSE(room.canMoveTo(midX, 0));
    EXPECT_FALSE(room.canMoveTo(midX, maxY));
    EXPECT_FALSE(room.canMoveTo(0, midY));
    EXPECT_FALSE(room.canMoveTo(maxX, midY));

    // Add all 4 doors
    room.addDoor(Direction::North);
    room.addDoor(Direction::South);
    room.addDoor(Direction::West);
    room.addDoor(Direction::East);

    EXPECT_EQ(room.getTile(midX, 0).getType(), TileType::Door);
    EXPECT_EQ(room.getTile(midX, maxY).getType(), TileType::Door);
    EXPECT_EQ(room.getTile(0, midY).getType(), TileType::Door);
    EXPECT_EQ(room.getTile(maxX, midY).getType(), TileType::Door);

    EXPECT_TRUE(room.canMoveTo(midX, 0));
    EXPECT_TRUE(room.canMoveTo(midX, maxY));
    EXPECT_TRUE(room.canMoveTo(0, midY));
    EXPECT_TRUE(room.canMoveTo(maxX, midY));
}

TEST(RoomTest, GetEnemyAtFindsLivingEnemyAndIgnoresDeadOrEmptyTiles) {
    Room room;
    auto goblin = std::make_unique<Goblin>();
    goblin->setPosition(4, 3);
    room.addEnemy(std::move(goblin));

    Enemy* found = room.getEnemyAt(4, 3);
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->getName(), "Goblin");
    EXPECT_EQ(room.getEnemyAt(2, 2), nullptr);

    // Dead enemy should no longer block or be returned
    found->takeDamage(999);
    ASSERT_FALSE(found->isAlive());
    EXPECT_EQ(room.getEnemyAt(4, 3), nullptr);
}

TEST(ChestTest, OpenTransfersLootOnceAndMarksChestAsOpened) {
    Chest chest(Position{3, 5}, std::make_unique<IronRing>());

    EXPECT_EQ(chest.getPosition().x, 3);
    EXPECT_EQ(chest.getPosition().y, 5);
    EXPECT_FALSE(chest.isOpened());

    std::unique_ptr<Item> loot = chest.open();
    ASSERT_NE(loot, nullptr);
    EXPECT_EQ(loot->getName(), "Iron ring");
    EXPECT_TRUE(chest.isOpened());

    // Second open returns nullptr
    EXPECT_EQ(chest.open(), nullptr);
}

TEST(RoomTest, AddChestAndGetChestAtHandleClosedAndOpenedChests) {
    Room room;
    room.addChest(Position{4, 3}, std::make_unique<RubyHeart>());

    ASSERT_EQ(room.getChests().size(), 1);
    EXPECT_EQ(room.getChestAt(2, 2), nullptr);

    Chest* chest = room.getChestAt(4, 3);
    ASSERT_NE(chest, nullptr);
    EXPECT_FALSE(chest->isOpened());

    std::unique_ptr<Item> loot = chest->open();
    ASSERT_NE(loot, nullptr);
    EXPECT_EQ(loot->getName(), "Ruby Heart");

    // Opened chest still occupies its tile (blocking movement) and yields no more loot
    Chest* openedChest = room.getChestAt(4, 3);
    ASSERT_NE(openedChest, nullptr);
    EXPECT_TRUE(openedChest->isOpened());
    EXPECT_EQ(openedChest->open(), nullptr);
}

// ==========================================
// 3. DungeonFloor Tests
// ==========================================

TEST(DungeonFloorTest, StartingRoomHasAllFourDoors) {
    DungeonFloor floor;
    const Room& startRoom = floor.getCurrentRoom();

    int midX = startRoom.getWidth() / 2;
    int midY = startRoom.getHeight() / 2;

    EXPECT_EQ(startRoom.getTile(midX, 0).getType(), TileType::Door);
    EXPECT_EQ(startRoom.getTile(midX, startRoom.getHeight() - 1).getType(), TileType::Door);
    EXPECT_EQ(startRoom.getTile(0, midY).getType(), TileType::Door);
    EXPECT_EQ(startRoom.getTile(startRoom.getWidth() - 1, midY).getType(), TileType::Door);
}

TEST(DungeonFloorTest, EdgeRoomsDoNotHaveOuterDoors) {
    DungeonFloor floor;

    // Move from starting room (2, 2) to top-left corner room (0, 0)
    floor.changeRoom(-1, -1);
    const Room& topLeftRoom = floor.getCurrentRoom();

    int midX = topLeftRoom.getWidth() / 2;
    int midY = topLeftRoom.getHeight() / 2;

    // Top-left room has no North or West neighbor -> must be walls
    EXPECT_EQ(topLeftRoom.getTile(midX, 0).getType(), TileType::Wall);
    EXPECT_EQ(topLeftRoom.getTile(0, midY).getType(), TileType::Wall);

    // But it DOES have South and East neighbors -> must be doors
    EXPECT_EQ(topLeftRoom.getTile(midX, topLeftRoom.getHeight() - 1).getType(), TileType::Door);
    EXPECT_EQ(topLeftRoom.getTile(topLeftRoom.getWidth() - 1, midY).getType(), TileType::Door);
}
