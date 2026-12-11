// AI generated unit tests by Antigravity

#include <gtest/gtest.h>

#include "core/CombatSystem.hpp"
#include "entities/Warrior.hpp"
#include "entities/Mage.hpp"
#include "entities/Enemies.hpp"

// Helper hero with configurable stats for edge-case combat tests (e.g. equal speed)
class CustomTestHero : public Hero {
    public:
        CustomTestHero(const std::string& name, const Stats& stats)
            : Hero(name, stats) {}

        std::string getClassName() const override { return "TestHero"; }
};

// ==========================================
// 1. Enemy Special Combat Actions & Sight
// ==========================================

TEST(EnemyCombatTest, GoblinSpecialCombatActionDealsStandardAttackDamage) {
    Warrior hero("Hero");
    Goblin goblin;

    int hpBefore = hero.getHp();
    int dealt = goblin.specialCombatAction(hero);

    // Goblin atk = 12, Warrior def = 25 -> 12 * (100 / 125) = 9
    EXPECT_EQ(dealt, 9);
    EXPECT_EQ(hero.getHp(), hpBefore - dealt);
}

TEST(EnemyCombatTest, SkeletonDealsBonusDamageBelowHalfHp) {
    CustomTestHero unarmoredHero("Target", Stats{.maxHp = 200, .attack = 10, .defense = 0, .speed = 5});
    Skeleton skeleton; // maxHp = 70, attack = 16

    // Above 50% HP -> normal attack (16)
    int normalDamage = skeleton.specialCombatAction(unarmoredHero);
    EXPECT_EQ(normalDamage, 16);

    // Drop Skeleton below 50% HP (70 / 2 = 35 -> set to < 35)
    // Skeleton defense = 18 -> deal enough damage to bring HP below 35
    skeleton.takeDamage(50);
    ASSERT_LT(skeleton.getHp(), skeleton.getMaxHp() / 2);

    // Below 50% HP -> 1.5x attack (16 * 1.5 = 24)
    int enragedDamage = skeleton.specialCombatAction(unarmoredHero);
    EXPECT_EQ(enragedDamage, 24);
    EXPECT_GT(enragedDamage, normalDamage);
}

TEST(EnemyCombatTest, BossSpecialCombatActionDealsDamageAndHeals) {
    CustomTestHero unarmoredHero("Target", Stats{.maxHp = 200, .attack = 10, .defense = 0, .speed = 5});
    Boss boss; // maxHp = 100, attack = 22

    // Wound boss first so healing can be observed
    boss.takeDamage(40);
    int bossHpBefore = boss.getHp();
    ASSERT_LT(bossHpBefore, boss.getMaxHp());

    int dealt = boss.specialCombatAction(unarmoredHero);
    int expectedHeal = static_cast<int>(dealt * 0.3);

    EXPECT_EQ(dealt, 22);
    EXPECT_EQ(boss.getHp(), bossHpBefore + expectedHeal);
}

TEST(EnemyCombatTest, EnemyCanSeeHeroOnlyWithinSightRangeAndFacingDirection) {
    Goblin goblin(Direction::South); // sightRange = 3
    goblin.setPosition(5, 3);

    // In front (South), within range 1..3
    EXPECT_TRUE(goblin.canSeeHero(Position{5, 4}));
    EXPECT_TRUE(goblin.canSeeHero(Position{5, 5}));
    EXPECT_TRUE(goblin.canSeeHero(Position{5, 6}));

    // Beyond sight range (step 4)
    EXPECT_FALSE(goblin.canSeeHero(Position{5, 7}));

    // Behind or to the sides
    EXPECT_FALSE(goblin.canSeeHero(Position{5, 2}));
    EXPECT_FALSE(goblin.canSeeHero(Position{4, 3}));
    EXPECT_FALSE(goblin.canSeeHero(Position{6, 4}));

    // Same tile as enemy (step starts at 1)
    EXPECT_FALSE(goblin.canSeeHero(Position{5, 3}));

    // Facing North (Skeleton sightRange = 4)
    Skeleton skeleton(Direction::North);
    skeleton.setPosition(8, 7);
    EXPECT_TRUE(skeleton.canSeeHero(Position{8, 3}));
    EXPECT_FALSE(skeleton.canSeeHero(Position{8, 2}));
    EXPECT_FALSE(skeleton.canSeeHero(Position{8, 8}));
}

// ==========================================
// 2. BattleSystem State & Actions Tests
// ==========================================

TEST(BattleSystemTest, StartsActiveAndRunEndsBattleWithoutDamage) {
    Warrior hero("Hero");
    Goblin goblin;
    CombatSystem battle(hero, goblin);

    EXPECT_TRUE(battle.isActive());

    battle.run();

    EXPECT_FALSE(battle.isActive());
    EXPECT_EQ(hero.getHp(), hero.getMaxHp());
    EXPECT_EQ(goblin.getHp(), goblin.getMaxHp());
    EXPECT_EQ(hero.getExp(), 0);
}

TEST(BattleSystemTest, InventoryActionKeepsBattleActive) {
    Warrior hero("Hero");
    Goblin goblin;
    CombatSystem battle(hero, goblin);

    battle.inventory();

    EXPECT_TRUE(battle.isActive());
    EXPECT_EQ(hero.getHp(), hero.getMaxHp());
    EXPECT_EQ(goblin.getHp(), goblin.getMaxHp());
}

// ==========================================
// 3. BattleSystem Turn Order & Outcomes
// ==========================================

TEST(BattleSystemTest, FasterHeroKillsEnemyBeforeCounterattack) {
    Warrior hero("Hero");     // speed = 8, attack = 15
    Skeleton skeleton;        // speed = 7, maxHp = 70

    // Weaken skeleton so a single hit from hero defeats it
    skeleton.takeDamage(80);
    ASSERT_TRUE(skeleton.isAlive());
    ASSERT_LE(skeleton.getHp(), 10);

    CombatSystem battle(hero, skeleton);
    battle.attack();

    EXPECT_FALSE(skeleton.isAlive());
    EXPECT_FALSE(battle.isActive());
    // Hero acted first and killed Skeleton, so Hero took no counterattack damage
    EXPECT_EQ(hero.getHp(), hero.getMaxHp());
    EXPECT_EQ(hero.getExp(), skeleton.getExpReward());
}

TEST(BattleSystemTest, EqualSpeedGivesPriorityToHero) {
    // Boss speed = 10, hero speed = 10 -> hero should strike first
    CustomTestHero hero("Duelist", Stats{.maxHp = 100, .attack = 200, .defense = 0, .speed = 10});
    Boss boss;

    CombatSystem battle(hero, boss);
    battle.attack();

    EXPECT_FALSE(boss.isAlive());
    EXPECT_FALSE(battle.isActive());
    EXPECT_EQ(hero.getHp(), hero.getMaxHp());
    // Boss expReward = 150 -> level 2, 50 exp
    EXPECT_EQ(hero.getLevel(), 2);
    EXPECT_EQ(hero.getExp(), 50);
}

TEST(BattleSystemTest, FasterEnemyKillsWeakHeroBeforeHeroCanAttack) {
    Warrior hero("Hero"); // speed = 8, maxHp = 120
    Goblin goblin;        // speed = 15, maxHp = 45

    // Leave hero with very low HP so Goblin kills hero on the first strike
    hero.takeDamage(145);
    ASSERT_TRUE(hero.isAlive());
    ASSERT_LE(hero.getHp(), 5);

    CombatSystem battle(hero, goblin);
    battle.attack();

    EXPECT_FALSE(hero.isAlive());
    EXPECT_FALSE(battle.isActive());
    // Goblin acted first and killed Hero, so Goblin took no damage and Hero gained no EXP
    EXPECT_EQ(goblin.getHp(), goblin.getMaxHp());
    EXPECT_EQ(hero.getExp(), 0);
}

TEST(BattleSystemTest, MultiTurnBattleEndsInHeroVictoryWithExp) {
    Warrior hero("Hero");
    Goblin goblin;
    CombatSystem battle(hero, goblin);

    int turns = 0;
    while (battle.isActive() && turns < 20) {
        battle.attack();
        ++turns;
    }

    EXPECT_FALSE(battle.isActive());
    EXPECT_TRUE(hero.isAlive());
    EXPECT_FALSE(goblin.isAlive());
    EXPECT_LT(hero.getHp(), hero.getMaxHp());
    EXPECT_EQ(hero.getExp(), goblin.getExpReward());
}

TEST(BattleSystemTest, MultiTurnBattleEndsInHeroDefeatAgainstBoss) {
    Mage mage("Merlin");
    Boss boss;
    CombatSystem battle(mage, boss);

    int turns = 0;
    while (battle.isActive() && turns < 20) {
        battle.attack();
        ++turns;
    }

    EXPECT_FALSE(battle.isActive());
    EXPECT_FALSE(mage.isAlive());
    EXPECT_TRUE(boss.isAlive());
    EXPECT_EQ(mage.getExp(), 0);
}
