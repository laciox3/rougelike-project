#include "ui/HudRenderer.hpp"
#include "ui/ColorPalette.hpp"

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
                           float x, float centerY, unsigned int size, sf::Color color, bool bold) {
    sf::Text text;
    text.setFont(font_);
    text.setCharacterSize(size);
    text.setFillColor(color);
    text.setString(content);
    if (bold) {
        text.setStyle(sf::Text::Bold);
    }
    sf::FloatRect bounds = text.getLocalBounds();
    text.setPosition(x - bounds.left, centerY - bounds.height / 2.f - bounds.top);
    window.draw(text);
}

void HudRenderer::drawBar(sf::RenderWindow& window, float x, float y, float width, float height,
                          float percent, sf::Color fillColor) {
    sf::RectangleShape bg(sf::Vector2f(width, height));
    bg.setPosition(x, y);
    bg.setFillColor(Palette::BarBg);
    window.draw(bg);

    float clamped = std::clamp(percent, 0.f, 1.f);
    sf::RectangleShape fill(sf::Vector2f(width * clamped, height));
    fill.setPosition(x, y);
    fill.setFillColor(fillColor);
    window.draw(fill);
}

void HudRenderer::drawTopBar(sf::RenderWindow& window, const Hero& hero) {
    const float windowW = window.getView().getSize().x;

    const float barX = 16.f;
    const float barY = 14.f;
    const float barW = windowW - 32.f;
    const float barH = 54.f;
    const float centerY = barY + barH / 2.f;

    sf::RectangleShape bar(sf::Vector2f(barW, barH));
    bar.setPosition(barX, barY);
    bar.setFillColor(Palette::PanelBg);
    bar.setOutlineThickness(3.f);
    bar.setOutlineColor(Palette::Border);
    window.draw(bar);

    // Name & Level
    drawText(window, hero.getName(), 36.f, centerY, 20, Palette::TextPrimary);
    drawText(window, "LV " + std::to_string(hero.getLevel()), 155.f, centerY, 18, Palette::TextPrimary);

    // HP
    float hpPercent = hero.getMaxHp() > 0 ? static_cast<float>(hero.getHp()) / hero.getMaxHp() : 0.f;
    sf::Color hpColor = Palette::HpHigh;
    if (hpPercent < 0.2f)
        hpColor = Palette::HpLow;
    else if (hpPercent < 0.5f)
        hpColor = Palette::HpMid;

    drawText(window, "HP", 255.f, centerY, 16, Palette::TextPrimary);
    drawBar(window, 298.f, centerY - 9.f, 175.f, 18.f, hpPercent, hpColor);
    drawText(window, std::to_string(hero.getHp()) + " / " + std::to_string(hero.getMaxHp()),
             488.f, centerY, 16, Palette::TextPrimary);

    // EXP
    float expPercent = static_cast<float>(hero.getExp()) / 100.f;
    drawText(window, "EXP", 635.f, centerY, 16, Palette::TextMuted);
    drawBar(window, 695.f, centerY - 7.f, 115.f, 14.f, expPercent, Palette::ExpFill);
    drawText(window, std::to_string(hero.getExp()) + " / 100", 825.f, centerY, 15, Palette::TextMuted);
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
    const float paddingX = 20.f;
    const float paddingY = 10.f;
    const float gapBelowHero = 8.f;

    float maxTextW = 0.f;
    for (const auto& l : lines) {
        sf::Text measure(l, font_, fontSize);
        maxTextW = std::max(maxTextW, measure.getLocalBounds().width);
    }

    const sf::Vector2f viewSize = window.getView().getSize();
    const float windowW = viewSize.x;
    const float windowH = viewSize.y;
    const float boxW = maxTextW + paddingX * 2.f;
    const float boxH = paddingY * 2.f + static_cast<float>(lines.size()) * lineHeight;

    float boxX = std::clamp(anchorPos.x - boxW / 2.f, 16.f, windowW - boxW - 16.f);
    float boxY = std::clamp(anchorPos.y + gapBelowHero, 80.f, windowH - boxH - 16.f);

    sf::RectangleShape popup(sf::Vector2f(boxW, boxH));
    popup.setPosition(boxX, boxY);
    popup.setFillColor(Palette::PanelBg);
    popup.setOutlineThickness(3.f);
    popup.setOutlineColor(Palette::Border);
    window.draw(popup);

    for (size_t i = 0; i < lines.size(); ++i) {
        sf::Text text(lines[i], font_, fontSize);
        text.setFillColor(Palette::TextPrimary);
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
