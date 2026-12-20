// AI generated unit tests by Antigravity

#include <gtest/gtest.h>
#include <memory>

#include "core/CombatSystem.hpp"
#include "entities/Enemies.hpp"
#include "entities/Hero.hpp"
#include "items/Abilities.hpp"

// ==========================================
// 1. Individual Abilities & PP Mechanics
// ==========================================

TEST(AbilityTest, BasicAttackHasInfinitePPAndDealsStandardDamage) {
    Hero hero("Hero", Stats{.maxHp = 100, .attack = 20, .defense = 0, .speed = 10});
    Goblin goblin; // defense = 5 -> 20 * (100 / 105) = 19
    BasicAttack basic;

    EXPECT_EQ(basic.getName(), "Basic Attack");
    EXPECT_EQ(basic.getMaxPP(), -1);
    EXPECT_TRUE(basic.isUsable());

    int hpBefore = goblin.getHp();
    std::string log = basic.use(hero, goblin);

    EXPECT_EQ(goblin.getHp(), hpBefore - 19);
    EXPECT_EQ(basic.getCurPP(), -1);
    EXPECT_TRUE(basic.isUsable());
    EXPECT_NE(log.find("Basic Attack"), std::string::npos);
}

TEST(AbilityTest, SlashDealsBonusDamageAndConsumesPP) {
    Hero hero("Hero", Stats{.maxHp = 100, .attack = 20, .defense = 0, .speed = 10});
    Goblin goblin; // defense = 5 -> (20 * 1.5 = 30) * (100 / 105) = 28
    Slash slash;

    ASSERT_EQ(slash.getMaxPP(), 15);
    ASSERT_EQ(slash.getCurPP(), 15);

    int hpBefore = goblin.getHp();
    slash.use(hero, goblin);

    EXPECT_EQ(goblin.getHp(), hpBefore - 28);
    EXPECT_EQ(slash.getCurPP(), 14);
}

TEST(AbilityTest, DrainDealsReducedDamageAndHealsHero) {
    Hero hero("Hero", Stats{.maxHp = 100, .attack = 20, .defense = 0, .speed = 10});
    Goblin goblin; // defense = 5 -> (20 * 0.75 = 15) * (100 / 105) = 14 -> heal = 7
    Drain drain;

    hero.takeDamage(40);
    ASSERT_EQ(hero.getHp(), 60);

    int enemyHpBefore = goblin.getHp();
    drain.use(hero, goblin);

    EXPECT_EQ(goblin.getHp(), enemyHpBefore - 14);
    EXPECT_EQ(hero.getHp(), 67);
    EXPECT_EQ(drain.getCurPP(), drain.getMaxPP() - 1);
}

TEST(AbilityTest, HealRestoresThirtyPercentMaxHpWithoutDamagingEnemy) {
    Hero hero("Hero", Stats{.maxHp = 100, .attack = 15, .defense = 0, .speed = 10});
    Goblin goblin;
    Heal heal;

    hero.takeDamage(50);
    ASSERT_EQ(hero.getHp(), 50);

    int enemyHpBefore = goblin.getHp();
    heal.use(hero, goblin);

    EXPECT_EQ(hero.getHp(), 80);
    EXPECT_EQ(goblin.getHp(), enemyHpBefore);
    EXPECT_EQ(heal.getCurPP(), heal.getMaxPP() - 1);
}

TEST(AbilityTest, AbilityCannotBeUsedWhenPPReachesZero) {
    Hero hero("Hero", Stats{.maxHp = 100, .attack = 15, .defense = 0, .speed = 10});
    Goblin goblin;
    Heal heal;

    for (int i = 0; i < heal.getMaxPP(); ++i) {
        ASSERT_TRUE(heal.isUsable());
        heal.use(hero, goblin);
    }

    EXPECT_EQ(heal.getCurPP(), 0);
    EXPECT_FALSE(heal.isUsable());

    hero.takeDamage(50);
    int hpBefore = hero.getHp();
    std::string log = heal.use(hero, goblin);

    EXPECT_EQ(hero.getHp(), hpBefore);
    EXPECT_EQ(heal.getCurPP(), 0);
    EXPECT_NE(log.find("Power Points"), std::string::npos);
}

TEST(AbilityTest, RestorePPRestoresToMaxAndPreservesInfinitePP) {
    Hero hero("Hero");
    Goblin goblin;

    // Infinite PP ability stays infinite after restorePP()
    BasicAttack basic;
    EXPECT_TRUE(basic.hasInfinitePP());
    basic.restorePP();
    EXPECT_EQ(basic.getCurPP(), -1);
    EXPECT_TRUE(basic.isUsable());

    // Finite PP ability restores back to maxPP
    Heal heal; // maxPP = 7
    EXPECT_FALSE(heal.hasInfinitePP());

    heal.use(hero, goblin);
    heal.use(hero, goblin);
    heal.use(hero, goblin);
    ASSERT_EQ(heal.getCurPP(), 4);

    heal.restorePP();
    EXPECT_EQ(heal.getCurPP(), 7);
    EXPECT_TRUE(heal.isUsable());

    // Even from 0 PP, restorePP() makes it usable again
    for (int i = 0; i < heal.getMaxPP(); ++i) {
        heal.use(hero, goblin);
    }
    ASSERT_EQ(heal.getCurPP(), 0);
    ASSERT_FALSE(heal.isUsable());

    heal.restorePP();
    EXPECT_EQ(heal.getCurPP(), 7);
    EXPECT_TRUE(heal.isUsable());
}

// ==========================================
// 2. Hero Ability Slots Management
// ==========================================

TEST(HeroAbilityTest, StartsWithBasicAttackInSlotZero) {
    Hero hero("Hero");

    ASSERT_EQ(hero.getAbilities().size(), 1);
    EXPECT_TRUE(hero.hasFreeAbilitySlot());
    ASSERT_NE(hero.getAbility(0), nullptr);
    EXPECT_EQ(hero.getAbility(0)->getName(), "Basic Attack");
    EXPECT_EQ(hero.getAbility(1), nullptr);
}

TEST(HeroAbilityTest, CanAddUpToFourAbilitiesAndRejectsExtraOrNull) {
    Hero hero("Hero");

    EXPECT_FALSE(hero.addAbility(nullptr));
    EXPECT_TRUE(hero.addAbility(std::make_unique<Slash>()));
    EXPECT_TRUE(hero.addAbility(std::make_unique<Drain>()));
    EXPECT_TRUE(hero.addAbility(std::make_unique<Heal>()));

    EXPECT_EQ(hero.getAbilities().size(), 4);
    EXPECT_FALSE(hero.hasFreeAbilitySlot());

    // 5th ability should be rejected
    EXPECT_FALSE(hero.addAbility(std::make_unique<Slash>()));
    EXPECT_EQ(hero.getAbilities().size(), 4);
}

TEST(HeroAbilityTest, CanReplaceAbilityAndRejectsInvalidIndexOrNull) {
    Hero hero("Hero");
    hero.addAbility(std::make_unique<Slash>());
    ASSERT_EQ(hero.getAbility(1)->getName(), "Slash");

    EXPECT_TRUE(hero.replaceAbility(1, std::make_unique<Heal>()));
    EXPECT_EQ(hero.getAbility(1)->getName(), "Heal");

    // Out-of-bounds index or nullptr should fail without altering existing slot
    EXPECT_FALSE(hero.replaceAbility(5, std::make_unique<Drain>()));
    EXPECT_FALSE(hero.replaceAbility(1, nullptr));
    EXPECT_EQ(hero.getAbility(1)->getName(), "Heal");
}

TEST(HeroAbilityTest, RestoreAllAbilitiesPPRestoresFiniteSkillsAndKeepsBasicInfinite) {
    Hero hero("Hero");
    hero.addAbility(std::make_unique<Slash>());
    hero.addAbility(std::make_unique<Heal>());
    Goblin goblin;

    hero.getAbility(1)->use(hero, goblin);
    hero.getAbility(2)->use(hero, goblin);
    ASSERT_LT(hero.getAbility(1)->getCurPP(), hero.getAbility(1)->getMaxPP());
    ASSERT_LT(hero.getAbility(2)->getCurPP(), hero.getAbility(2)->getMaxPP());

    hero.restoreAllAbilitiesPP();

    EXPECT_TRUE(hero.getAbility(0)->hasInfinitePP());
    EXPECT_EQ(hero.getAbility(0)->getCurPP(), -1);
    EXPECT_EQ(hero.getAbility(1)->getCurPP(), hero.getAbility(1)->getMaxPP());
    EXPECT_EQ(hero.getAbility(2)->getCurPP(), hero.getAbility(2)->getMaxPP());
}

// ==========================================
// 3. CombatSystem Integration with Abilities
// ==========================================

TEST(CombatAbilityTest, AttackUsesSelectedAbilitySlotAndResetsMenuToMain) {
    Hero hero("Hero", Stats{.maxHp = 120, .attack = 20, .defense = 0, .speed = 20});
    hero.addAbility(std::make_unique<Slash>());
    Goblin goblin; // speed = 15, defense = 5 -> Slash deals 28 dmg

    CombatSystem battle(hero, goblin);
    battle.setMenuState(CombatMenuState::AbilitySelect);
    ASSERT_EQ(battle.getMenuState(), CombatMenuState::AbilitySelect);

    int enemyHpBefore = goblin.getHp();
    battle.attack(1);

    EXPECT_EQ(goblin.getHp(), enemyHpBefore - 28);
    EXPECT_EQ(hero.getAbility(1)->getCurPP(), 14);
    EXPECT_EQ(battle.getMenuState(), CombatMenuState::Main);
}

TEST(CombatAbilityTest, EmptySlotDoesNotSpendTurnOrTriggerEnemyCounterattack) {
    Hero hero("Hero");
    Goblin goblin;
    CombatSystem battle(hero, goblin);
    battle.setMenuState(CombatMenuState::AbilitySelect);

    battle.attack(3); // Hero only has slot 0

    EXPECT_EQ(hero.getHp(), hero.getMaxHp());
    EXPECT_EQ(goblin.getHp(), goblin.getMaxHp());
    EXPECT_EQ(battle.getMenuState(), CombatMenuState::AbilitySelect);
    EXPECT_NE(battle.getBattleLog().find("No ability"), std::string::npos);
}

TEST(CombatAbilityTest, DepletedAbilityDoesNotSpendTurnOrTriggerEnemyCounterattack) {
    Hero hero("Hero");
    hero.addAbility(std::make_unique<Heal>());
    Goblin goblin;

    // Drain all PP from Heal
    Ability* heal = hero.getAbility(1);
    while (heal->isUsable()) {
        heal->use(hero, goblin);
    }

    CombatSystem battle(hero, goblin);
    battle.setMenuState(CombatMenuState::AbilitySelect);

    battle.attack(1);

    EXPECT_EQ(hero.getHp(), hero.getMaxHp());
    EXPECT_EQ(goblin.getHp(), goblin.getMaxHp());
    EXPECT_EQ(battle.getMenuState(), CombatMenuState::AbilitySelect);
    EXPECT_NE(battle.getBattleLog().find("Power Points"), std::string::npos);
}

TEST(CombatAbilityTest, RunSetsBattleLogAndEndsBattle) {
    Hero hero("Hero");
    Goblin goblin;
    CombatSystem battle(hero, goblin);

    battle.run();

    EXPECT_FALSE(battle.isActive());
    EXPECT_NE(battle.getBattleLog().find("ran away"), std::string::npos);
}
