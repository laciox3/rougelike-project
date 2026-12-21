#include "core/Game.hpp"
#include "items/RandomLootFactory.hpp"

int main() {
    Game game(std::make_unique<RandomLootFactory>());
    game.run();
}
