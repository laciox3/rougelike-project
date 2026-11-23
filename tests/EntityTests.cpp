// AI generated unit tests by Antigravity

#include <gtest/gtest.h>
#include <memory>

#include "core/Stats.hpp"
#include "core/Position.hpp"
#include "entities/Character.hpp"
#include "entities/Hero.hpp"
#include "entities/Warrior.hpp"
#include "entities/Mage.hpp"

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
    hero.heal(500);
    EXPECT_EQ(hero.getHp(), 100);
}

// ==========================================
// 2. Hero Progression & Position Tests
// ==========================================

TEST(HeroTest, PositionDefaultsToZeroAndCanBeUpdated) {
    Warrior warrior("Aragorn");
    EXPECT_EQ(warrior.getPosition().x, 0);
    EXPECT_EQ(warrior.getPosition().y, 0);

    warrior.setPosition(6, 4);
    EXPECT_EQ(warrior.getPosition().x, 6);
    EXPECT_EQ(warrior.getPosition().y, 4);
}

TEST(HeroTest, GainExpHandlesSingleAndMultipleLevelUps) {
    Mage mage("Gandalf");
    EXPECT_EQ(mage.getLevel(), 1);
    EXPECT_EQ(mage.getExp(), 0);

    // Not enough for level up
    mage.gainExp(50);
    EXPECT_EQ(mage.getLevel(), 1);
    EXPECT_EQ(mage.getExp(), 50);

    // Crosses 100 EXP threshold -> level 2, 20 leftover EXP
    mage.gainExp(70);
    EXPECT_EQ(mage.getLevel(), 2);
    EXPECT_EQ(mage.getExp(), 20);

    // Multiple level ups in one call (+250 EXP -> +2 levels, 70 leftover EXP)
    mage.gainExp(250);
    EXPECT_EQ(mage.getLevel(), 4);
    EXPECT_EQ(mage.getExp(), 70);
}

// ==========================================
// 3. Hero Subclasses & Polymorphism Tests
// ==========================================

TEST(HeroTest, WarriorAndMagePolymorphismAndStats) {
    std::unique_ptr<Hero> warrior = std::make_unique<Warrior>("Conan");
    std::unique_ptr<Hero> mage = std::make_unique<Mage>("Merlin");

    EXPECT_EQ(warrior->getClassName(), "Warrior");
    EXPECT_EQ(warrior->getName(), "Conan");
    EXPECT_EQ(warrior->getMaxHp(), 120);
    EXPECT_EQ(warrior->getAttack(), 15);
    EXPECT_EQ(warrior->getDefense(), 25);
    EXPECT_EQ(warrior->getSpeed(), 8);

    EXPECT_EQ(mage->getClassName(), "Mage");
    EXPECT_EQ(mage->getName(), "Merlin");
    EXPECT_EQ(mage->getMaxHp(), 80);
    EXPECT_EQ(mage->getAttack(), 24);
    EXPECT_EQ(mage->getDefense(), 10);
    EXPECT_EQ(mage->getSpeed(), 14);

    // Verify class archetype differences
    EXPECT_GT(warrior->getMaxHp(), mage->getMaxHp());
    EXPECT_GT(warrior->getDefense(), mage->getDefense());
    EXPECT_GT(mage->getAttack(), warrior->getAttack());
    EXPECT_GT(mage->getSpeed(), warrior->getSpeed());
}
