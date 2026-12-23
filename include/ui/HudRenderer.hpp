#pragma once

#include "entities/Hero.hpp"

#include <SFML/Graphics.hpp>
#include <string>

class HudRenderer {
private:
    sf::Font font_;

    void drawText(sf::RenderWindow& window, const std::string& content,
                  float x, float y, unsigned int size, sf::Color color, bool bold = false);
    void drawBar(sf::RenderWindow& window, float x, float y, float width, float height,
                 float percent, sf::Color fillColor);
    void drawTopBar(sf::RenderWindow& window, const Hero& hero);
    void drawLootPopup(sf::RenderWindow& window, const std::string& statusMessage, sf::Vector2f anchorPos);

public:
    HudRenderer();

    void render(sf::RenderWindow& window, const Hero& hero, const std::string& statusMessage, sf::Vector2f heroPopupAnchor);
};
