#pragma once

#include "entities/Hero.hpp"
#include "items/Item.hpp"

#include <SFML/Graphics.hpp>

class ItemSwapRenderer {
private:
    sf::Font font_;

    void drawText(sf::RenderWindow& window, const std::string& content,
                  float x, float y, unsigned int size, sf::Color color, bool bold = false);

public:
    ItemSwapRenderer();

    void render(sf::RenderWindow& window, const Hero& hero, const Item& newItem, CollectResult swapType);
};