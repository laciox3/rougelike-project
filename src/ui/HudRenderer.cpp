#include "ui/HudRenderer.hpp"

#include <algorithm>
#include <iostream>
#include <sstream>
#include <vector>

HudRenderer::HudRenderer() {
    if (!font_.loadFromFile("assets/font.ttf")) {
        std::cerr << "Failed to load font\n";
    }
}

void HudRenderer::drawText(sf::RenderWindow& window, const std::string& content,
                           float x, float y, unsigned int size, sf::Color color, bool bold) {
    sf::Text text;
    text.setFont(font_);
    text.setCharacterSize(size);
    text.setFillColor(color);
    text.setString(content);
    text.setPosition(x, y);
    text.setOutlineThickness(2.f);
    text.setOutlineColor(sf::Color::Black);
    if (bold) {
        text.setStyle(sf::Text::Bold);
    }
    window.draw(text);
}

void HudRenderer::drawBar(sf::RenderWindow& window, float x, float y, float width, float height,
                          float percent, sf::Color fillColor) {
    sf::RectangleShape bg(sf::Vector2f(width, height));
    bg.setPosition(x, y);
    bg.setFillColor(sf::Color(55, 60, 70));
    bg.setOutlineThickness(2.f);
    bg.setOutlineColor(sf::Color::Black);
    window.draw(bg);

    float clamped = std::clamp(percent, 0.f, 1.f);
    sf::RectangleShape fill(sf::Vector2f(width * clamped, height));
    fill.setPosition(x, y);
    fill.setFillColor(fillColor);
    window.draw(fill);
}

void HudRenderer::drawTopBar(sf::RenderWindow& window, const Hero& hero) {
    const float windowW = static_cast<float>(window.getSize().x);
    const sf::Color gold(255, 215, 80);

    sf::RectangleShape bar(sf::Vector2f(windowW - 20.f, 66.f));
    bar.setPosition(10.f, 10.f);
    bar.setFillColor(sf::Color(25, 30, 38));
    bar.setOutlineThickness(2.f);
    bar.setOutlineColor(sf::Color(170, 180, 195));
    window.draw(bar);

    // Name & Level
    drawText(window, hero.getName(), 28.f, 16.f, 20, sf::Color::White, true);
    drawText(window, "LVL " + std::to_string(hero.getLevel()), 28.f, 44.f, 15, gold, true);

    // HP Bar
    float hpPercent = hero.getMaxHp() > 0 ? static_cast<float>(hero.getHp()) / hero.getMaxHp() : 0.f;
    sf::Color hpColor = sf::Color(16, 194, 6);
    if (hpPercent < 0.2f)
        hpColor = sf::Color(209, 21, 21);
    else if (hpPercent < 0.5f)
        hpColor = sf::Color(231, 232, 34);

    drawText(window, "HP: " + std::to_string(hero.getHp()) + " / " + std::to_string(hero.getMaxHp()),
             165.f, 16.f, 15, sf::Color::White);
    drawBar(window, 165.f, 42.f, 230.f, 16.f, hpPercent, hpColor);

    // EXP Bar
    float expPercent = static_cast<float>(hero.getExp()) / 100.f;
    drawText(window, "EXP: " + std::to_string(hero.getExp()) + " / 100",
             435.f, 16.f, 15, sf::Color(150, 200, 255));
    drawBar(window, 435.f, 44.f, 170.f, 12.f, expPercent, sf::Color(70, 150, 255));
}

void HudRenderer::drawLootPopup(sf::RenderWindow& window, const std::string& statusMessage, sf::Vector2f anchorPos) {
    if (statusMessage.empty()) return;

    std::vector<std::string> lines;
    std::istringstream stream(statusMessage);
    std::string line;
    while (std::getline(stream, line)) {
        if (!line.empty()) {
            lines.push_back(line);
        }
    }
    if (lines.empty()) return;

    const unsigned int fontSize = 17;
    const float lineHeight = 24.f;
    const float paddingX = 18.f;
    const float paddingY = 10.f;
    const float gapBelowHero = 8.f;

    float maxTextW = 0.f;
    for (const auto& l : lines) {
        sf::Text measure(l, font_, fontSize);
        maxTextW = std::max(maxTextW, measure.getLocalBounds().width);
    }

    const float windowW = static_cast<float>(window.getSize().x);
    const float windowH = static_cast<float>(window.getSize().y);
    const float boxW = maxTextW + paddingX * 2.f;
    const float boxH = paddingY * 2.f + static_cast<float>(lines.size()) * lineHeight;

    float boxX = std::clamp(anchorPos.x - boxW / 2.f, 10.f, windowW - boxW - 10.f);
    float boxY = std::clamp(anchorPos.y + gapBelowHero, 84.f, windowH - boxH - 10.f);

    sf::RectangleShape popup(sf::Vector2f(boxW, boxH));
    popup.setPosition(boxX, boxY);
    popup.setFillColor(sf::Color::Black);
    popup.setOutlineThickness(2.f);
    popup.setOutlineColor(sf::Color::White);
    window.draw(popup);

    for (size_t i = 0; i < lines.size(); ++i) {
        sf::Text text(lines[i], font_, fontSize);
        text.setFillColor(sf::Color::White);
        sf::FloatRect bounds = text.getLocalBounds();
        float textX = boxX + (boxW - bounds.width) / 2.f - bounds.left;
        float textY = boxY + paddingY + static_cast<float>(i) * lineHeight + (lineHeight - bounds.height) / 2.f - bounds.top;
        text.setPosition(textX, textY);
        window.draw(text);
    }
}

void HudRenderer::render(sf::RenderWindow& window, const Hero& hero, const std::string& statusMessage, sf::Vector2f heroPopupAnchor) {
    drawTopBar(window, hero);
    drawLootPopup(window, statusMessage, heroPopupAnchor);
}
