#pragma once

enum class TileType
{
    Floor,
    Wall,
    DangerZone,
    SpikeTrap,
    Door
};

class Tile {
    private:
        TileType type_;

    public:
        Tile(TileType type = TileType::Floor) : type_(type) {}

        TileType getType() const { return type_; }
        void setType(TileType type) { type_ = type; }

        bool isWalkable() const { return type_ != TileType::Wall; }
};