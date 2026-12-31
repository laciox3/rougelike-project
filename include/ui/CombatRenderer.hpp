#pragma once

#include "core/CombatSystem.hpp"

#include <SFML/Graphics.hpp>

class CombatRenderer {
private:
    sf::Font font_;

    void drawHealthBar(sf::RenderWindow& window, const Character& character,
                       float x, float y, float width, float height);

    void drawActionMenu(sf::RenderWindow& window, const CombatSystem& battle);

public:
    CombatRenderer();

    void render(sf::RenderWindow& window, const CombatSystem& battle);

    void renderGameOver(sf::RenderWindow& window);
    void renderVictory(sf::RenderWindow& window);
};