#include "ui/CombatRenderer.hpp"
#include "ui/ColorPalette.hpp"

#include <iostream>
#include <algorithm>

void CombatRenderer::drawHealthBar(sf::RenderWindow& window, const Character& character,
                                   float x, float y, float width, float height) {
    // draw hp bar background
    sf::RectangleShape healthBarBackground(sf::Vector2f(width, height));
    healthBarBackground.setPosition(x, y);
    healthBarBackground.setFillColor(Palette::BarBg);
    window.draw(healthBarBackground);

    // calculate %hp
    float hpPercent = character.getMaxHp() > 0 ? static_cast<float>(character.getHp()) / character.getMaxHp() : 0.f;
    hpPercent = std::clamp(hpPercent, 0.f, 1.f);

    // draw hp bar
    sf::RectangleShape healthBar(sf::Vector2f(width * hpPercent, height));
    healthBar.setPosition(x, y);
    if (hpPercent < 0.2f)
        healthBar.setFillColor(Palette::HpLow);
    else if (hpPercent < 0.5f)
        healthBar.setFillColor(Palette::HpMid);
    else
        healthBar.setFillColor(Palette::HpHigh);
    window.draw(healthBar);

    // draw hp text above health bar
    sf::Text hpText;
    hpText.setFont(font_);
    hpText.setCharacterSize(18);
    hpText.setFillColor(Palette::TextPrimary);
    hpText.setString(character.getName() + " " + std::to_string(character.getHp()) +
                     "/" + std::to_string(character.getMaxHp()));
    hpText.setPosition(x, y - 28.f);
    window.draw(hpText);
}

void CombatRenderer::drawActionMenu(sf::RenderWindow& window, const CombatSystem& battle) {
    // draw battle log on the left
    sf::RectangleShape battleLog(sf::Vector2f(620, 228));
    battleLog.setPosition(20, 520);
    battleLog.setFillColor(Palette::PanelBg);
    battleLog.setOutlineThickness(3.f);
    battleLog.setOutlineColor(Palette::Border);
    window.draw(battleLog);

    // battle log text
    sf::Text logText;
    logText.setFont(font_);
    logText.setCharacterSize(18);
    logText.setFillColor(Palette::TextPrimary);
    logText.setString(battle.getBattleLog());
    logText.setPosition(40, 540);
    window.draw(logText);

    // draw action menu on the right
    sf::RectangleShape actionMenu(sf::Vector2f(344, 228));
    actionMenu.setPosition(660, 520);
    actionMenu.setFillColor(Palette::PanelBg);
    actionMenu.setOutlineThickness(3.f);
    actionMenu.setOutlineColor(Palette::Border);
    window.draw(actionMenu);

    if (!battle.isActive()) {
        sf::Text endText;
        endText.setFont(font_);
        endText.setCharacterSize(18);
        endText.setFillColor(Palette::TextPrimary);
        if (!battle.getEnemy().isAlive())
            endText.setString("Victory!\nPress Enter to continue");
        else
            endText.setString("Escaped!\nPress Enter to continue");
        endText.setPosition(685, 555);
        window.draw(endText);
        return;
    }

    switch (battle.getMenuState()) {
        case CombatMenuState::Main: { // draw action choice
            sf::Text attackText;
            attackText.setFont(font_);
            attackText.setCharacterSize(18);
            attackText.setFillColor(Palette::TextPrimary);
            attackText.setString("1 - Attack");
            attackText.setPosition(685, 555);
            window.draw(attackText);

            sf::Text inventoryText;
            inventoryText.setFont(font_);
            inventoryText.setCharacterSize(18);
            inventoryText.setFillColor(Palette::TextPrimary);
            inventoryText.setString("2 - Inventory");
            inventoryText.setPosition(685, 605);
            window.draw(inventoryText);

            sf::Text runText;
            runText.setFont(font_);
            runText.setCharacterSize(18);
            runText.setFillColor(Palette::TextPrimary);
            runText.setString("3 - Run");
            runText.setPosition(685, 655);
            window.draw(runText);

            break;
        }

        case CombatMenuState::InventorySelect: {
            const auto& consumables = battle.getHero().getInventory().getConsumables();
            sf::Text consumableText;
            consumableText.setFont(font_);
            consumableText.setCharacterSize(18);
            consumableText.setFillColor(Palette::TextPrimary);

            if (consumables.empty()) {
                consumableText.setString("Empty");
                consumableText.setFillColor(Palette::TextMuted);
                consumableText.setPosition(685, 555);
                window.draw(consumableText);
            } else {
                for (size_t i = 0; i < consumables.size(); ++i) {
                    consumableText.setString(std::to_string(i + 1) + ": " + consumables[i]->getName());
                    consumableText.setPosition(685, 538.f + i * 38.f);

                    if (!consumables[i]->canUse(battle.getHero()))
                        consumableText.setFillColor(Palette::TextMuted);
                    else
                        consumableText.setFillColor(Palette::TextPrimary);

                    window.draw(consumableText);
                }
            }

            sf::Text backText;
            backText.setFont(font_);
            backText.setCharacterSize(16);
            backText.setFillColor(Palette::TextMuted);
            backText.setString("Backspace - back");
            backText.setPosition(685, 708.f);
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
    heroShape.setOutlineColor(Palette::Border);
    window.draw(heroShape);

    // draw enemy
    sf::RectangleShape enemyShape(sf::Vector2f(100, 200));
    enemyShape.setPosition(700, 260);
    enemyShape.setFillColor(Palette::Enemy);
    enemyShape.setOutlineThickness(2.f);
    enemyShape.setOutlineColor(Palette::Border);
    window.draw(enemyShape);

    // draw health bars
    drawHealthBar(window, hero, 150.f, 210.f, 200.f, 22.f);
    drawHealthBar(window, enemy, 650.f, 210.f, 200.f, 22.f);

    // bullet hell section
    if (battle.getPhase() == CombatPhase::EnemyDodge) {
        const DodgeArena& arena = battle.getArena();
        float arenaX = (1024.f - arena.getWidth()) / 2.f;
        float arenaY = 490.f;

        // window
        sf::RectangleShape dodgeArenaWindow(sf::Vector2f(arena.getWidth(), arena.getHeight()));
        dodgeArenaWindow.setPosition(arenaX, arenaY);
        dodgeArenaWindow.setFillColor(Palette::PanelBg);
        dodgeArenaWindow.setOutlineThickness(3.f);
        dodgeArenaWindow.setOutlineColor(Palette::Border);
        window.draw(dodgeArenaWindow);

        // player
        float r = arena.getPlayerRadius();
        sf::CircleShape player(r);
        // substract r so center of circle is in player position
        player.setPosition(arenaX + arena.getPlayerPos().x - r, arenaY + arena.getPlayerPos().y - r);
        player.setFillColor(sf::Color(255, 220, 30, arena.isInvulnerable() ? 100 : 255));
        window.draw(player);

        // bullet
        for (const auto& p : arena.getProjectiles()) {
            sf::CircleShape bullet(p.radius);
            bullet.setPosition(arenaX + p.pos.x - p.radius, arenaY + p.pos.y - p.radius);
            bullet.setFillColor(Palette::Enemy);
            window.draw(bullet);
        }

    } else {
        drawActionMenu(window, battle); // draw action menu on the bottom
    }
}

void CombatRenderer::renderGameOver(sf::RenderWindow& window) {
    // death screen renderer
    sf::Text gameOverHeader;
    gameOverHeader.setFont(font_);
    gameOverHeader.setCharacterSize(64);
    gameOverHeader.setFillColor(Palette::DangerText);
    gameOverHeader.setString("GAME OVER");

    // center header
    sf::FloatRect headerBounds = gameOverHeader.getLocalBounds();
    gameOverHeader.setOrigin(headerBounds.left + headerBounds.width / 2.f, headerBounds.top + headerBounds.height / 2.f);
    gameOverHeader.setPosition(window.getView().getSize().x / 2.f, 300.f);
    window.draw(gameOverHeader);

    sf::Text gameOverHint;
    gameOverHint.setFont(font_);
    gameOverHint.setCharacterSize(22);
    gameOverHint.setFillColor(Palette::TextPrimary);
    gameOverHint.setString("Press R to restart or Q to quit");

    // center hint
    sf::FloatRect hintBounds = gameOverHint.getLocalBounds();
    gameOverHint.setOrigin(hintBounds.left + hintBounds.width / 2.f, hintBounds.top + hintBounds.height / 2.f);
    gameOverHint.setPosition(window.getView().getSize().x / 2.f, 400.f);
    window.draw(gameOverHint);
}

void CombatRenderer::renderVictory(sf::RenderWindow& window) {
    // death screen renderer
    sf::Text victoryHeader;
    victoryHeader.setFont(font_);
    victoryHeader.setCharacterSize(64);
    victoryHeader.setFillColor(Palette::HpHigh);
    victoryHeader.setString("VICTORY");

    // center header
    sf::FloatRect headerBounds = victoryHeader.getLocalBounds();
    victoryHeader.setOrigin(headerBounds.left + headerBounds.width / 2.f, headerBounds.top + headerBounds.height / 2.f);
    victoryHeader.setPosition(window.getView().getSize().x / 2.f, 300.f);
    window.draw(victoryHeader);

    sf::Text VcitoryHint;
    VcitoryHint.setFont(font_);
    VcitoryHint.setCharacterSize(22);
    VcitoryHint.setFillColor(Palette::TextPrimary);
    VcitoryHint.setString("Press R to restart or Q to quit");

    // center hint
    sf::FloatRect hintBounds = VcitoryHint.getLocalBounds();
    VcitoryHint.setOrigin(hintBounds.left + hintBounds.width / 2.f, hintBounds.top + hintBounds.height / 2.f);
    VcitoryHint.setPosition(window.getView().getSize().x / 2.f, 400.f);
    window.draw(VcitoryHint);
}
