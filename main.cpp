#include "core/Game.hpp"
#include "items/RandomLootFactory.hpp"
#include "world/RandomFloorGenerator.hpp"

int main() {
    Game game(std::make_unique<RandomLootFactory>(), std::make_unique<RandomFloorGenerator>());
    game.run();
}
