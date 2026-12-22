// AI generated unit tests by Antigravity

#include <gtest/gtest.h>
#include <memory>

#include "core/Stats.hpp"
#include "core/Position.hpp"
#include "entities/Character.hpp"
#include "entities/Hero.hpp"

// ==========================================
// 1. Character & Combat Math Tests
// ==========================================

TEST(CharacterTest, InitialStateAndGetters) {
    Stats stats{.maxHp = 100, .attack = 20, .defense = 50, .speed = 10};
    Character character("TestDummy", stats);

    EXPECT_EQ(character.getName(), "TestDummy");
    EXPECT_EQ(character.getHp(), 100);
    EXPECT_EQ(character.getMaxHp(), 100);
    EXPECT_EQ(character.getAttack(), 20);
    EXPECT_EQ(character.getDefense(), 50);
    EXPECT_EQ(character.getSpeed(), 10);
    EXPECT_TRUE(character.isAlive());
}

TEST(CharacterTest, TakeDamageAppliesDefenseFormula) {
    // Defense = 100 -> damage multiplier = 100 / (100 + 100) = 0.5
    Character armored("Knight", Stats{.maxHp = 100, .attack = 10, .defense = 100, .speed = 5});
    armored.takeDamage(40);
    EXPECT_EQ(armored.getHp(), 80);

    // Defense = 0 -> full damage
    Character unarmored("Peasant", Stats{.maxHp = 100, .attack = 10, .defense = 0, .speed = 5});
    unarmored.takeDamage(30);
    EXPECT_EQ(unarmored.getHp(), 70);
}

TEST(CharacterTest, TakeDamageDealsAtLeastOneDamage) {
    Character tank("Fortress", Stats{.maxHp = 100, .attack = 5, .defense = 1000, .speed = 1});
    tank.takeDamage(1);
    EXPECT_EQ(tank.getHp(), 99);
}

TEST(CharacterTest, LethalDamageClampsToZeroAndKillsCharacter) {
    Character target("Goblin", Stats{.maxHp = 50, .attack = 5, .defense = 0, .speed = 10});
    target.takeDamage(999);

    EXPECT_EQ(target.getHp(), 0);
    EXPECT_FALSE(target.isAlive());
}

TEST(CharacterTest, HealRestoresHpWithoutExceedingMaxHp) {
    Character hero("Healer", Stats{.maxHp = 100, .attack = 10, .defense = 0, .speed = 10});
    hero.takeDamage(60);
    EXPECT_EQ(hero.getHp(), 40);

    hero.heal(25);
    EXPECT_EQ(hero.getHp(), 65);

    // Overhealing should clamp to maxHp
    int restored = hero.heal(500);
    EXPECT_EQ(restored, 35);
    EXPECT_EQ(hero.getHp(), 100);
}

TEST(CharacterTest, NonPositiveDamageAndHealAmountsDoNothing) {
    Character target("Target", Stats{.maxHp = 100, .attack = 10, .defense = 0, .speed = 10});

    EXPECT_EQ(target.takeDamage(0), 0);
    EXPECT_EQ(target.takeDamage(-25), 0);
    EXPECT_EQ(target.getHp(), 100);

    target.takeDamage(30);
    ASSERT_EQ(target.getHp(), 70);

    EXPECT_EQ(target.heal(0), 0);
    EXPECT_EQ(target.heal(-20), 0);
    EXPECT_EQ(target.getHp(), 70);
}

// ==========================================
// 2. Hero Progression & Position Tests
// ==========================================

TEST(HeroTest, PositionDefaultsToZeroAndCanBeUpdated) {
    Hero hero("Aragorn");
    EXPECT_EQ(hero.getPosition().x, 0);
    EXPECT_EQ(hero.getPosition().y, 0);

    hero.setPosition(6, 4);
    EXPECT_EQ(hero.getPosition().x, 6);
    EXPECT_EQ(hero.getPosition().y, 4);
}

TEST(HeroTest, GainExpHandlesSingleAndMultipleLevelUps) {
    Hero hero("Gandalf");
    EXPECT_EQ(hero.getLevel(), 1);
    EXPECT_EQ(hero.getExp(), 0);

    // Not enough for level up
    hero.gainExp(50);
    EXPECT_EQ(hero.getLevel(), 1);
    EXPECT_EQ(hero.getExp(), 50);

    // Crosses 100 EXP threshold -> level 2, 20 leftover EXP
    hero.gainExp(70);
    EXPECT_EQ(hero.getLevel(), 2);
    EXPECT_EQ(hero.getExp(), 20);

    // Multiple level ups in one call (+250 EXP -> +2 levels, 70 leftover EXP)
    hero.gainExp(250);
    EXPECT_EQ(hero.getLevel(), 4);
    EXPECT_EQ(hero.getExp(), 70);
}

TEST(HeroTest, GainExpReturnsLevelsGainedAndIncreasesBaseStats) {
    Hero hero("Hero", Stats{.maxHp = 100, .attack = 10, .defense = 10, .speed = 5});
    hero.takeDamage(30); // 70/100 HP (defense 10 -> 30 * 100/110 = 27 dmg -> 73 HP)
    int hpBefore = hero.getHp();

    // Below threshold -> 0 levels gained, stats unchanged
    EXPECT_EQ(hero.gainExp(50), 0);
    EXPECT_EQ(hero.getMaxHp(), 100);
    EXPECT_EQ(hero.getAttack(), 10);
    EXPECT_EQ(hero.getDefense(), 10);
    EXPECT_EQ(hero.getSpeed(), 5);

    // 1 level up -> +10 maxHp (and +10 heal), +2 atk, +2 def, +1 spd
    EXPECT_EQ(hero.gainExp(70), 1);
    EXPECT_EQ(hero.getMaxHp(), 110);
    EXPECT_EQ(hero.getHp(), hpBefore + 10);
    EXPECT_EQ(hero.getAttack(), 12);
    EXPECT_EQ(hero.getDefense(), 12);
    EXPECT_EQ(hero.getSpeed(), 6);

    // 2 level ups in one call (+250 EXP from 20 -> 270 -> +2 levels)
    EXPECT_EQ(hero.gainExp(250), 2);
    EXPECT_EQ(hero.getMaxHp(), 130);
    EXPECT_EQ(hero.getHp(), hpBefore + 30);
    EXPECT_EQ(hero.getAttack(), 16);
    EXPECT_EQ(hero.getDefense(), 16);
    EXPECT_EQ(hero.getSpeed(), 8);
}

// ==========================================
// 3. Hero Default & Custom Stats Tests
// ==========================================

TEST(HeroTest, DefaultAndCustomStatsWorkPolymorphically) {
    std::unique_ptr<Character> defaultHero = std::make_unique<Hero>("Hero");
    std::unique_ptr<Character> customHero = std::make_unique<Hero>("Custom", Stats{.maxHp = 80, .attack = 24, .defense = 10, .speed = 14});

    EXPECT_EQ(defaultHero->getName(), "Hero");
    EXPECT_EQ(defaultHero->getMaxHp(), 120);
    EXPECT_EQ(defaultHero->getAttack(), 15);
    EXPECT_EQ(defaultHero->getDefense(), 25);
    EXPECT_EQ(defaultHero->getSpeed(), 8);

    EXPECT_EQ(customHero->getName(), "Custom");
    EXPECT_EQ(customHero->getMaxHp(), 80);
    EXPECT_EQ(customHero->getAttack(), 24);
    EXPECT_EQ(customHero->getDefense(), 10);
    EXPECT_EQ(customHero->getSpeed(), 14);
}
