#include "ui/ItemSwapRenderer.hpp"

#include <iostream>

ItemSwapRenderer::ItemSwapRenderer() {
    if (!font_.loadFromFile("assets/font.ttf")) {
        std::cerr << "Failed to load font\n";
    }
}

void ItemSwapRenderer::drawText(sf::RenderWindow& window, const std::string& content,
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

void ItemSwapRenderer::render(sf::RenderWindow& window, const Hero& hero, const Item& newItem, CollectResult swapType) {
    // main panel background
    sf::RectangleShape panel(sf::Vector2f(760.f, 560.f));
    panel.setPosition(132.f, 104.f);
    panel.setFillColor(sf::Color(25, 30, 38));
    panel.setOutlineThickness(3.f);
    panel.setOutlineColor(sf::Color::White);
    window.draw(panel);

    // header
    drawText(window, "SLOTS FULL - CHOOSE SLOT TO REPLACE", 172.f, 128.f, 24, sf::Color(255, 215, 80), true);

    // new item preview box
    sf::RectangleShape newItemBox(sf::Vector2f(680.f, 100.f));
    newItemBox.setPosition(172.f, 175.f);
    newItemBox.setFillColor(sf::Color(35, 42, 54));
    newItemBox.setOutlineThickness(2.f);
    newItemBox.setOutlineColor(sf::Color(255, 215, 80));
    window.draw(newItemBox);

    drawText(window, "New: " + newItem.getName(), 192.f, 190.f, 20, sf::Color(255, 215, 80), true);
    drawText(window, newItem.getDescription(), 192.f, 226.f, 16, sf::Color(210, 215, 225));

    // Current slots list
    drawText(window, "Current slots:", 172.f, 298.f, 18, sf::Color::White, true);

    const float slotStartY = 335.f;
    const float slotStepY = 62.f;

    auto drawSlotRow = [&](size_t index, const std::string& label, bool locked) {
        float y = slotStartY + index * slotStepY;

        sf::RectangleShape row(sf::Vector2f(680.f, 50.f));
        row.setPosition(172.f, y);
        row.setFillColor(locked ? sf::Color(30, 33, 40) : sf::Color(40, 48, 60));
        row.setOutlineThickness(2.f);
        row.setOutlineColor(locked ? sf::Color(90, 95, 105) : sf::Color(180, 190, 205));
        window.draw(row);

        sf::Color textColor = locked ? sf::Color(130, 130, 130) : sf::Color::White;
        drawText(window, label, 192.f, y + 13.f, 17, textColor);
    };

    switch (swapType) {
        case CollectResult::NeedsAbilitySwap: {
            const auto& abilities = hero.getAbilities();
            for (size_t i = 0; i < abilities.size(); ++i) {
                bool locked = (i == 0);
                std::string ppText = abilities[i]->hasInfinitePP()
                                         ? "(inf)"
                                         : "(" + std::to_string(abilities[i]->getCurPP()) + "/" + std::to_string(abilities[i]->getMaxPP()) + ")";
                std::string label = std::to_string(i + 1) + ": " + abilities[i]->getName() + " " + ppText;
                if (locked) {
                    label += " [LOCKED]";
                } else {
                    label += " - " + abilities[i]->getDescription();
                }
                drawSlotRow(i, label, locked);
            }
            drawText(window, "Press 2-4 to replace   |   Backspace to discard", 172.f, 610.f, 18, sf::Color(200, 205, 215));
            break;
        }

        case CollectResult::NeedsRelicSwap: {
            const auto& relics = hero.getInventory().getRelics();
            for (size_t i = 0; i < relics.size(); ++i) {
                std::string label = std::to_string(i + 1) + ": " + relics[i]->getName() + " - " + relics[i]->getDescription();
                drawSlotRow(i, label, false);
            }
            drawText(window, "Press 1-4 to replace   |   Backspace to discard", 172.f, 610.f, 18, sf::Color(200, 205, 215));
            break;
        }

        case CollectResult::NeedsConsumableSwap: {
            const auto& consumables = hero.getInventory().getConsumables();
            for (size_t i = 0; i < consumables.size(); ++i) {
                std::string label = std::to_string(i + 1) + ": " + consumables[i]->getName() + " - " + consumables[i]->getDescription();
                drawSlotRow(i, label, false);
            }
            drawText(window, "Press 1-4 to replace   |   Backspace to discard", 172.f, 610.f, 18, sf::Color(200, 205, 215));
            break;
        }

        default:
            break;
    }
}
