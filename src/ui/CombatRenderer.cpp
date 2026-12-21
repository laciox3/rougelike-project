#include "ui/CombatRenderer.hpp"

#include <iostream>
#include <algorithm>

void CombatRenderer::drawHealthBar(sf::RenderWindow& window, const Character& character,
                                   float x, float y, float width, float height) {

    // draw hp bar background
    sf::RectangleShape healthBarBackground(sf::Vector2f(width, height));
    healthBarBackground.setPosition(x, y);
    healthBarBackground.setFillColor(sf::Color(89, 89, 89)); // dark gray
    healthBarBackground.setOutlineThickness(2.f);
    healthBarBackground.setOutlineColor(sf::Color::Black);
    window.draw(healthBarBackground);

    // calculate %hp
    float hpPercent = static_cast<float>(character.getHp()) / character.getMaxHp();
    hpPercent = std::clamp(hpPercent, 0.f, 1.f);

    // draw hp bar
    sf::RectangleShape healthBar(sf::Vector2f(width * hpPercent, height));
    healthBar.setPosition(x, y);
    if (hpPercent < 0.1f)
        healthBar.setFillColor(sf::Color(209, 21, 21)); // red bar
    else if (hpPercent < 0.5f)
        healthBar.setFillColor(sf::Color(231, 232, 34)); // yellow bar
    else
        healthBar.setFillColor(sf::Color(16, 194, 6)); // green bar
    window.draw(healthBar);

    // draw hp text above health bar
    sf::Text hpText;
    hpText.setFont(font_);
    hpText.setCharacterSize(18);
    hpText.setFillColor(sf::Color::White);
    hpText.setString(character.getName() + " " + std::to_string(character.getHp()) +
                     "/" + std::to_string(character.getMaxHp()));
    hpText.setPosition(x, y - 26.f);
    window.draw(hpText);
}

void CombatRenderer::drawActionMenu(sf::RenderWindow& window, const CombatSystem& battle) {
    // draw battle log on the left
    sf::RectangleShape battleLog(sf::Vector2f(620, 228));
    battleLog.setPosition(20, 520);
    battleLog.setFillColor(sf::Color(25, 30, 38));
    battleLog.setOutlineThickness(3.f);
    battleLog.setOutlineColor(sf::Color::White);
    window.draw(battleLog);

    // battle log text
    sf::Text logText;
    logText.setFont(font_);
    logText.setCharacterSize(18);
    logText.setFillColor(sf::Color::White);
    logText.setString(battle.getBattleLog());
    logText.setOutlineThickness(2.f);
    logText.setOutlineColor(sf::Color::Black);
    logText.setPosition(40, 540);
    window.draw(logText);

    // draw action menu on the right
    sf::RectangleShape actionMenu(sf::Vector2f(344, 228));
    actionMenu.setPosition(660, 520);
    actionMenu.setFillColor(sf::Color(25, 30, 38));
    actionMenu.setOutlineThickness(3.f);
    actionMenu.setOutlineColor(sf::Color::White);
    window.draw(actionMenu);

    if (!battle.isActive()) {
        sf::Text endText;
        endText.setFont(font_);
        endText.setCharacterSize(18);
        endText.setFillColor(sf::Color::White);
        if (!battle.getEnemy().isAlive())
            endText.setString("Victory!\nPress Enter to continue");
        else
            endText.setString("Escaped!\nPress Enter to continue");
        endText.setPosition(685, 555);
        endText.setOutlineThickness(2.f);
        endText.setOutlineColor(sf::Color::Black);
        window.draw(endText);
        return;
    }

    switch (battle.getMenuState()) {
        case CombatMenuState::Main: { // draw action choice
            // attack option
            sf::Text attackText;
            attackText.setFont(font_);
            attackText.setCharacterSize(18);
            attackText.setFillColor(sf::Color::White);
            attackText.setString("1 - Attack");
            attackText.setPosition(685, 555);
            attackText.setOutlineThickness(2.f);
            attackText.setOutlineColor(sf::Color::Black);
            window.draw(attackText);

            // inventory option
            sf::Text inventoryText;
            inventoryText.setFont(font_);
            inventoryText.setCharacterSize(18);
            inventoryText.setFillColor(sf::Color::White);
            inventoryText.setString("2 - Inventory");
            inventoryText.setPosition(685, 605);
            inventoryText.setOutlineThickness(2.f);
            inventoryText.setOutlineColor(sf::Color::Black);
            window.draw(inventoryText);

            // run option
            sf::Text runText;
            runText.setFont(font_);
            runText.setCharacterSize(18);
            runText.setFillColor(sf::Color::White);
            runText.setString("3 - Run");
            runText.setPosition(685, 655);
            runText.setOutlineThickness(2.f);
            runText.setOutlineColor(sf::Color::Black);
            window.draw(runText);

            break;
        }
        case CombatMenuState::AbilitySelect: { // draw ability choice
            const auto& abilities = battle.getHero().getAbilities();
            for (size_t i = 0; i < abilities.size(); ++i) {
                sf::Text abilityText;
                abilityText.setFont(font_);
                abilityText.setCharacterSize(18);
                if (!abilities[i]->isUsable())
                    abilityText.setFillColor(sf::Color(130, 130, 130)); // grey if pp == 0
                else
                    abilityText.setFillColor(sf::Color::White);

                std::string ppText;
                if (abilities[i]->hasInfinitePP())
                    ppText = "(inf)";
                else
                    ppText = "(" + std::to_string(abilities[i]->getCurPP()) + "/" + std::to_string(abilities[i]->getMaxPP()) + ")";

                abilityText.setString(std::to_string(i + 1) + ": " + abilities[i]->getName() + " " + ppText);
                abilityText.setPosition(685, 538.f + i * 38.f);
                abilityText.setOutlineThickness(2.f);
                abilityText.setOutlineColor(sf::Color::Black);
                window.draw(abilityText);
            }

            sf::Text backText;
            backText.setFont(font_);
            backText.setCharacterSize(18);
            backText.setFillColor(sf::Color::White);
            backText.setString("Backspace - go back");
            backText.setPosition(685, 705.f);
            backText.setOutlineThickness(2.f);
            backText.setOutlineColor(sf::Color::Black);
            window.draw(backText);

            break;
        }

        case CombatMenuState::InventorySelect: {
            const auto& consumables = battle.getHero().getInventory().getConsumables();
            sf::Text consumableText;
            consumableText.setFont(font_);
            consumableText.setCharacterSize(18);
            consumableText.setFillColor(sf::Color::White);
            consumableText.setOutlineThickness(2.f);
            consumableText.setOutlineColor(sf::Color::Black);

            if (consumables.empty()) {
                consumableText.setString("Empty");
                consumableText.setPosition(685, 555);
                window.draw(consumableText);
            } else {
                for (size_t i = 0; i < consumables.size(); ++i) {
                    consumableText.setString(std::to_string(i + 1) + ": " + consumables[i]->getName());
                    consumableText.setPosition(685, 538.f + i * 38.f);

                    if (!consumables[i]->canUse(battle.getHero()))
                        consumableText.setFillColor(sf::Color(130, 130, 130)); // grey if cant use
                    else
                        consumableText.setFillColor(sf::Color::White);

                    window.draw(consumableText);
                }
            }

            sf::Text backText;
            backText.setFont(font_);
            backText.setCharacterSize(18);
            backText.setFillColor(sf::Color::White);
            backText.setString("Backspace - go back");
            backText.setPosition(685, 705.f);
            backText.setOutlineThickness(2.f);
            backText.setOutlineColor(sf::Color::Black);
            window.draw(backText);

            break;
        }
    }
}

CombatRenderer::CombatRenderer() {
    if (!font_.loadFromFile("assets/font.ttf")) {
        std::cerr << "Failed to load font\n";
    }
}

void CombatRenderer::render(sf::RenderWindow& window, const CombatSystem& battle) {
    const Hero& hero = battle.getHero();
    const Enemy& enemy = battle.getEnemy();

    // draw hero
    sf::RectangleShape heroShape(sf::Vector2f(100, 200));
    heroShape.setPosition(200, 260);
    heroShape.setFillColor(sf::Color(100, 100, 255)); // blue
    heroShape.setOutlineThickness(2.f);
    heroShape.setOutlineColor(sf::Color::Black);
    window.draw(heroShape);

    // draw enemy
    sf::RectangleShape enemyShape(sf::Vector2f(100, 200));
    enemyShape.setPosition(700, 260);
    enemyShape.setFillColor(sf::Color(255, 100, 100)); // red
    enemyShape.setOutlineThickness(2.f);
    enemyShape.setOutlineColor(sf::Color::Black);
    window.draw(enemyShape);

    // draw health bars
    drawHealthBar(window, hero, 150.f, 210.f, 200.f, 24.f);
    drawHealthBar(window, enemy, 650.f, 210.f, 200.f, 24.f);

    // draw action menu on the bottom
    drawActionMenu(window, battle);
}

void CombatRenderer::renderGameOver(sf::RenderWindow& window) {

    // death screen renderer
    sf::Text gameOverHeader;
    gameOverHeader.setFont(font_);
    gameOverHeader.setCharacterSize(64);
    gameOverHeader.setFillColor(sf::Color(128, 0, 0)); // dark red
    gameOverHeader.setStyle(sf::Text::Bold);
    gameOverHeader.setString("GAME OVER");
    gameOverHeader.setOutlineThickness(2.f);
    gameOverHeader.setOutlineColor(sf::Color::Black);

    // center header
    sf::FloatRect headerBounds = gameOverHeader.getLocalBounds();
    gameOverHeader.setOrigin(headerBounds.left + headerBounds.width / 2.f, headerBounds.top + headerBounds.height / 2.f);
    gameOverHeader.setPosition(window.getSize().x / 2.f, 300.f);
    window.draw(gameOverHeader);

    sf::Text gameOverHint;
    gameOverHint.setFont(font_);
    gameOverHint.setCharacterSize(24);
    gameOverHint.setFillColor(sf::Color::White);
    gameOverHint.setString("Press R to restart or Q to quit");
    gameOverHint.setOutlineThickness(2.f);
    gameOverHint.setOutlineColor(sf::Color::Black);

    // center hint
    sf::FloatRect hintBounds = gameOverHint.getLocalBounds();
    gameOverHint.setOrigin(hintBounds.left + hintBounds.width / 2.f, hintBounds.top + hintBounds.height / 2.f);
    gameOverHint.setPosition(window.getSize().x / 2.f, 400.f);
    window.draw(gameOverHint);
}
