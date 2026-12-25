#include "ui/ItemSwapRenderer.hpp"
#include "ui/ColorPalette.hpp"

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
    if (bold) {
        text.setStyle(sf::Text::Bold);
    }
    window.draw(text);
}

void ItemSwapRenderer::render(sf::RenderWindow& window, const Hero& hero, const Item& newItem, CollectResult swapType) {
    // main panel background
    sf::RectangleShape panel(sf::Vector2f(760.f, 560.f));
    panel.setPosition(132.f, 104.f);
    panel.setFillColor(Palette::PanelBg);
    panel.setOutlineThickness(3.f);
    panel.setOutlineColor(Palette::Border);
    window.draw(panel);

    // header
    drawText(window, "SLOTS FULL - CHOOSE SLOT TO REPLACE", 172.f, 128.f, 22, Palette::TextPrimary);

    // new item preview box
    sf::RectangleShape newItemBox(sf::Vector2f(680.f, 96.f));
    newItemBox.setPosition(172.f, 175.f);
    newItemBox.setFillColor(Palette::PanelBg);
    newItemBox.setOutlineThickness(2.f);
    newItemBox.setOutlineColor(Palette::TextPrimary);
    window.draw(newItemBox);

    drawText(window, newItem.getName(), 192.f, 190.f, 20, Palette::TextPrimary);
    drawText(window, newItem.getDescription(), 192.f, 226.f, 16, Palette::TextPrimary);

    // Current slots list
    drawText(window, "Current slots:", 172.f, 298.f, 18, Palette::TextPrimary);

    const float slotStartY = 335.f;
    const float slotStepY = 62.f;

    auto drawSlotRow = [&](size_t index, const std::string& label, bool locked) {
        float y = slotStartY + index * slotStepY;

        sf::RectangleShape row(sf::Vector2f(680.f, 50.f));
        row.setPosition(172.f, y);
        row.setFillColor(Palette::PanelBg);
        row.setOutlineThickness(2.f);
        row.setOutlineColor(locked ? Palette::BorderMuted : Palette::Border);
        window.draw(row);

        sf::Color textColor = locked ? Palette::TextMuted : Palette::TextPrimary;
        drawText(window, label, 192.f, y + 14.f, 17, textColor);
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
            drawText(window, "Press 2-4 to replace   |   Backspace to discard", 172.f, 610.f, 17, Palette::TextMuted);
            break;
        }

        case CollectResult::NeedsRelicSwap: {
            const auto& relics = hero.getInventory().getRelics();
            for (size_t i = 0; i < relics.size(); ++i) {
                std::string label = std::to_string(i + 1) + ": " + relics[i]->getName() + " - " + relics[i]->getDescription();
                drawSlotRow(i, label, false);
            }
            drawText(window, "Press 1-4 to replace   |   Backspace to discard", 172.f, 610.f, 17, Palette::TextMuted);
            break;
        }

        case CollectResult::NeedsConsumableSwap: {
            const auto& consumables = hero.getInventory().getConsumables();
            for (size_t i = 0; i < consumables.size(); ++i) {
                std::string label = std::to_string(i + 1) + ": " + consumables[i]->getName() + " - " + consumables[i]->getDescription();
                drawSlotRow(i, label, false);
            }
            drawText(window, "Press 1-4 to replace   |   Backspace to discard", 172.f, 610.f, 17, Palette::TextMuted);
            break;
        }

        default:
            break;
    }
}
