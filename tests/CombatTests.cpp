// AI generated unit tests by Antigravity

#include <cmath>
#include <gtest/gtest.h>
#include <memory>

#include "combat/AttackPatterns.hpp"
#include "combat/DodgeArena.hpp"
#include "core/CombatSystem.hpp"
#include "entities/Enemies.hpp"
#include "items/Relics.hpp"

// ==========================================
// 1. Enemy Sight & Loot Flags
// ==========================================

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

TEST(EnemyCombatTest, GetSightTilesReturnsOrderedRayInFacingDirection) {
    Goblin southGoblin(Direction::South); // sightRange = 3
    southGoblin.setPosition(4, 2);
    auto southTiles = southGoblin.getSightTiles();
    ASSERT_EQ(southTiles.size(), 3);
    EXPECT_EQ(southTiles[0].x, 4);
    EXPECT_EQ(southTiles[0].y, 3);
    EXPECT_EQ(southTiles[2].x, 4);
    EXPECT_EQ(southTiles[2].y, 5);

    Goblin westGoblin(Direction::West);
    westGoblin.setPosition(5, 5);
    auto westTiles = westGoblin.getSightTiles();
    ASSERT_EQ(westTiles.size(), 3);
    EXPECT_EQ(westTiles[0].x, 4);
    EXPECT_EQ(westTiles[0].y, 5);
    EXPECT_EQ(westTiles[2].x, 2);
    EXPECT_EQ(westTiles[2].y, 5);
}

TEST(EnemyCombatTest, OnlyBossDropsRelicByDefault) {
    Goblin goblin;
    Skeleton skeleton;
    Boss boss;

    EXPECT_FALSE(goblin.dropsRelic());
    EXPECT_FALSE(skeleton.dropsRelic());
    EXPECT_TRUE(boss.dropsRelic());
}

// ==========================================
// 2. DodgeArena Physics, Bounds & Collisions
// ==========================================

TEST(DodgeArenaTest, StartPhaseCentersPlayerClearsProjectilesAndResetsTimers) {
    DodgeArena arena;
    arena.spawnProjectile(Projectile{{50.f, 50.f}, {10.f, 0.f}, 5.f});
    ASSERT_EQ(arena.getProjectiles().size(), 1);

    arena.startPhase(10.0f);

    EXPECT_FLOAT_EQ(arena.getPlayerPos().x, arena.getWidth() / 2.f);
    EXPECT_FLOAT_EQ(arena.getPlayerPos().y, arena.getHeight() / 2.f);
    EXPECT_TRUE(arena.getProjectiles().empty());
    EXPECT_FALSE(arena.isInvulnerable());
    EXPECT_FALSE(arena.isFinished());
    EXPECT_FLOAT_EQ(arena.getRemainingTime(), 10.0f);
}

TEST(DodgeArenaTest, PlayerMovementNormalizesDiagonalAndClampsToArenaBounds) {
    DodgeArena arenaHorizontal;
    DodgeArena arenaDiagonal;
    arenaHorizontal.startPhase(5.0f);
    arenaDiagonal.startPhase(5.0f);

    const float speed = 100.f;
    const float dt = 0.2f; // expected travel distance = 20 px

    arenaHorizontal.update(dt, Vec2{1.f, 0.f}, speed);
    arenaDiagonal.update(dt, Vec2{1.f, 1.f}, speed);

    float horizDist = arenaHorizontal.getPlayerPos().x - (arenaHorizontal.getWidth() / 2.f);
    float dx = arenaDiagonal.getPlayerPos().x - (arenaDiagonal.getWidth() / 2.f);
    float dy = arenaDiagonal.getPlayerPos().y - (arenaDiagonal.getHeight() / 2.f);
    float diagDist = std::sqrt(dx * dx + dy * dy);

    EXPECT_NEAR(horizDist, 20.f, 0.001f);
    EXPECT_NEAR(diagDist, 20.f, 0.001f);

    // Push player far past top-left and bottom-right corners -> must clamp by playerRadius
    arenaHorizontal.update(1.0f, Vec2{-1.f, -1.f}, 5000.f);
    EXPECT_FLOAT_EQ(arenaHorizontal.getPlayerPos().x, arenaHorizontal.getPlayerRadius());
    EXPECT_FLOAT_EQ(arenaHorizontal.getPlayerPos().y, arenaHorizontal.getPlayerRadius());

    arenaHorizontal.update(1.0f, Vec2{1.f, 1.f}, 5000.f);
    EXPECT_FLOAT_EQ(arenaHorizontal.getPlayerPos().x, arenaHorizontal.getWidth() - arenaHorizontal.getPlayerRadius());
    EXPECT_FLOAT_EQ(arenaHorizontal.getPlayerPos().y, arenaHorizontal.getHeight() - arenaHorizontal.getPlayerRadius());
}

TEST(DodgeArenaTest, SpawnRejectsInvalidRadiusAndErasesOutOfBoundsProjectiles) {
    DodgeArena arena;
    arena.startPhase(5.0f);

    // Encapsulation guard: non-positive radius projectiles are ignored
    arena.spawnProjectile(Projectile{{100.f, 100.f}, {0.f, 0.f}, 0.f});
    arena.spawnProjectile(Projectile{{100.f, 100.f}, {0.f, 0.f}, -3.f});
    EXPECT_TRUE(arena.getProjectiles().empty());

    // Valid projectile moves and is cleaned up once far outside the arena (> width + 40)
    arena.spawnProjectile(Projectile{{230.f, 20.f}, {200.f, 0.f}, 5.f});
    ASSERT_EQ(arena.getProjectiles().size(), 1);

    arena.update(0.1f, Vec2{0.f, 0.f}, 100.f); // moves to x = 250 (within 40px margin)
    EXPECT_EQ(arena.getProjectiles().size(), 1);

    arena.update(0.3f, Vec2{0.f, 0.f}, 100.f); // moves to x = 310 (> 240 + 40) -> erased
    EXPECT_TRUE(arena.getProjectiles().empty());
}

TEST(DodgeArenaTest, CollisionTriggersHitActivatesIFramesAndExpiresAfterDuration) {
    DodgeArena arena;
    arena.startPhase(5.0f);
    Vec2 center = arena.getPlayerPos();

    // Two overlapping projectiles directly on the player
    arena.spawnProjectile(Projectile{center, {0.f, 0.f}, 5.f});
    arena.spawnProjectile(Projectile{center, {0.f, 0.f}, 5.f});

    // First update registers exactly 1 hit, consumes 1 bullet, and enables i-frames
    EXPECT_TRUE(arena.update(0.016f, Vec2{0.f, 0.f}, 100.f));
    EXPECT_TRUE(arena.isInvulnerable());
    EXPECT_EQ(arena.getProjectiles().size(), 1);

    // Second update while invulnerable does NOT register another hit
    EXPECT_FALSE(arena.update(0.1f, Vec2{0.f, 0.f}, 100.f));
    EXPECT_TRUE(arena.isInvulnerable());
    EXPECT_EQ(arena.getProjectiles().size(), 1);

    // Advance past 0.7s invulnerability duration -> remaining overlapping bullet now hits
    EXPECT_TRUE(arena.update(0.7f, Vec2{0.f, 0.f}, 100.f));
    EXPECT_TRUE(arena.getProjectiles().empty());
}

TEST(DodgeArenaTest, PhaseFinishesWhenTimerExpiresAndIgnoresNonPositiveDt) {
    DodgeArena arena;
    arena.startPhase(1.0f);

    EXPECT_FALSE(arena.update(0.f, Vec2{1.f, 0.f}, 200.f));
    EXPECT_FALSE(arena.update(-0.5f, Vec2{1.f, 0.f}, 200.f));
    EXPECT_FLOAT_EQ(arena.getRemainingTime(), 1.0f);

    arena.update(1.1f, Vec2{0.f, 0.f}, 100.f);
    EXPECT_TRUE(arena.isFinished());
    EXPECT_FLOAT_EQ(arena.getRemainingTime(), 0.f);

    // Further updates after finishing do nothing
    Vec2 posAfterFinish = arena.getPlayerPos();
    EXPECT_FALSE(arena.update(0.5f, Vec2{1.f, 0.f}, 200.f));
    EXPECT_FLOAT_EQ(arena.getPlayerPos().x, posAfterFinish.x);
}

// ==========================================
// 3. Polymorphic Attack Patterns
// ==========================================

TEST(AttackPatternTest, RainPatternSpawnsGridAlignedDownwardBulletsDeterministically) {
    DodgeArena arenaA;
    DodgeArena arenaB;
    RainPattern rainA(123);
    RainPattern rainB(123);

    rainA.reset();
    rainB.reset();
    rainA.update(0.35f, arenaA);
    rainB.update(0.35f, arenaB);

    ASSERT_FALSE(arenaA.getProjectiles().empty());
    ASSERT_EQ(arenaA.getProjectiles().size(), arenaB.getProjectiles().size());

    for (size_t i = 0; i < arenaA.getProjectiles().size(); ++i) {
        const auto& pA = arenaA.getProjectiles()[i];
        const auto& pB = arenaB.getProjectiles()[i];
        EXPECT_FLOAT_EQ(pA.pos.x, pB.pos.x);
        EXPECT_FLOAT_EQ(pA.pos.y, 0.f);
        EXPECT_FLOAT_EQ(pA.vel.x, 0.f);
        EXPECT_GT(pA.vel.y, 0.f);
    }
}

TEST(AttackPatternTest, SideWavePatternSpawnsLeftMovingWallFromRightEdgeWithGap) {
    DodgeArena arena;
    SideWavePattern wave;

    wave.reset();
    wave.update(0.05f, arena); // reset sets spawnTimer_ = 0.9f, so first wave spawns immediately

    ASSERT_FALSE(arena.getProjectiles().empty());
    for (const auto& p : arena.getProjectiles()) {
        EXPECT_FLOAT_EQ(p.pos.x, arena.getWidth());
        EXPECT_LT(p.vel.x, 0.f);
        EXPECT_FLOAT_EQ(p.vel.y, 0.f);
        // First wave (waveIndex 0) leaves a passable gap around y = 52
        EXPECT_GE(std::abs(p.pos.y - 52.f), 25.f);
    }
}

TEST(AttackPatternTest, AimedBurstPatternAimsProjectileVelocityTowardPlayerPosition) {
    DodgeArena arena;
    arena.startPhase(5.0f);
    // Move player away from center to an asymmetric target point
    arena.update(0.3f, Vec2{-1.f, 1.f}, 180.f);
    Vec2 target = arena.getPlayerPos();

    AimedBurstPattern aimed(77);
    aimed.reset();
    aimed.update(0.1f, arena); // 0.25 + 0.10 >= 0.28 -> spawns 1 aimed bullet

    ASSERT_EQ(arena.getProjectiles().size(), 1);
    const Projectile& p = arena.getProjectiles()[0];

    float expectedDx = target.x - p.pos.x;
    float expectedDy = target.y - p.pos.y;
    float expectedLen = std::sqrt(expectedDx * expectedDx + expectedDy * expectedDy);
    ASSERT_GT(expectedLen, 0.001f);

    float speed = std::sqrt(p.vel.x * p.vel.x + p.vel.y * p.vel.y);
    ASSERT_GT(speed, 0.f);

    // Normalized velocity vector must match normalized (target - spawnPos) vector
    EXPECT_NEAR(p.vel.x / speed, expectedDx / expectedLen, 0.001f);
    EXPECT_NEAR(p.vel.y / speed, expectedDy / expectedLen, 0.001f);
}

// ==========================================
// 4. CombatSystem Two-Phase Flow & Outcomes
// ==========================================

TEST(CombatSystemTest, StartsInPlayerTurnAndRunEndsBattleWithoutDamage) {
    Hero hero("Hero");
    Goblin goblin;
    CombatSystem battle(hero, goblin);

    EXPECT_TRUE(battle.isActive());
    EXPECT_EQ(battle.getPhase(), CombatPhase::PlayerTurn);

    battle.run();

    EXPECT_FALSE(battle.isActive());
    EXPECT_EQ(battle.getPhase(), CombatPhase::Ended);
    EXPECT_EQ(hero.getHp(), hero.getMaxHp());
    EXPECT_EQ(goblin.getHp(), goblin.getMaxHp());
    EXPECT_EQ(hero.getExp(), 0);
}

TEST(CombatSystemTest, EmptyInventorySlotKeepsPlayerTurnWithoutStartingDodge) {
    Hero hero("Hero");
    Goblin goblin;
    CombatSystem battle(hero, goblin);

    battle.setMenuState(CombatMenuState::InventorySelect);
    battle.useConsumable(0);

    EXPECT_TRUE(battle.isActive());
    EXPECT_EQ(battle.getPhase(), CombatPhase::PlayerTurn);
    EXPECT_EQ(battle.getMenuState(), CombatMenuState::InventorySelect);
    EXPECT_NE(battle.getBattleLog().find("No item"), std::string::npos);
}

TEST(CombatSystemTest, LethalAttackEndsBattleImmediatelyWithoutDodgePhase) {
    Hero hero("Hero", Stats{.maxHp = 100, .attack = 200, .defense = 0, .speed = 20});
    Goblin goblin;
    CombatSystem battle(hero, goblin);

    battle.attack();

    ASSERT_FALSE(battle.isActive());
    EXPECT_EQ(battle.getPhase(), CombatPhase::Ended);
    EXPECT_FALSE(goblin.isAlive());
    EXPECT_EQ(hero.getHp(), hero.getMaxHp());
    EXPECT_EQ(hero.getExp(), goblin.getExpReward());

    // Repeated calls on an ended battle have no effect
    int expAfterWin = hero.getExp();
    std::string logAfterWin = battle.getBattleLog();
    battle.attack();
    battle.useConsumable(0);
    battle.run();
    EXPECT_EQ(hero.getExp(), expAfterWin);
    EXPECT_EQ(battle.getBattleLog(), logAfterWin);
}

TEST(CombatSystemTest, NonLethalAttackEntersEnemyDodgeAndBlocksMenuActionsUntilPhaseEnds) {
    Hero hero("Hero"); // attack = 15
    Enemy dummy("Dummy", Stats{.maxHp = 100, .attack = 10, .defense = 0, .speed = 5}, 50);
    CombatSystem battle(hero, dummy);

    battle.attack();

    EXPECT_TRUE(battle.isActive());
    EXPECT_EQ(battle.getPhase(), CombatPhase::EnemyDodge);
    EXPECT_EQ(dummy.getHp(), 85);

    // Menu actions (attack / run) must be ignored during EnemyDodge
    battle.attack();
    battle.run();
    EXPECT_TRUE(battle.isActive());
    EXPECT_EQ(battle.getPhase(), CombatPhase::EnemyDodge);
    EXPECT_EQ(dummy.getHp(), 85);

    // Survive the 10-second dodge phase -> returns to PlayerTurn
    battle.update(10.0f, Vec2{0.f, 0.f});
    EXPECT_EQ(battle.getPhase(), CombatPhase::PlayerTurn);
    EXPECT_TRUE(battle.isActive());

    // Now hero can attack again
    battle.attack();
    EXPECT_EQ(dummy.getHp(), 70);
}

TEST(CombatSystemTest, SwiftBootsRelicIncreasesPlayerDodgeSpeedInArena) {
    Hero slowHero("Slow");
    Hero fastHero("Fast");
    fastHero.addRelic(std::make_unique<SwiftBoots>()); // +10 speed

    Enemy dummyA("DummyA", Stats{.maxHp = 100, .attack = 10, .defense = 0, .speed = 5}, 10);
    Enemy dummyB("DummyB", Stats{.maxHp = 100, .attack = 10, .defense = 0, .speed = 5}, 10);
    CombatSystem battleSlow(slowHero, dummyA);
    CombatSystem battleFast(fastHero, dummyB);

    battleSlow.attack();
    battleFast.attack();

    battleSlow.update(0.25f, Vec2{1.f, 0.f});
    battleFast.update(0.25f, Vec2{1.f, 0.f});

    EXPECT_GT(battleFast.getArena().getPlayerPos().x, battleSlow.getArena().getPlayerPos().x);
}

TEST(CombatSystemTest, StandingStillAgainstBossTakesDamageAndCanDefeatHero) {
    Hero fragileHero("Fragile", Stats{.maxHp = 25, .attack = 10, .defense = 0, .speed = 8});
    Boss boss; // attack = 22, AimedBurstPattern shoots directly at stationary player
    CombatSystem battle(fragileHero, boss);

    battle.attack();
    ASSERT_EQ(battle.getPhase(), CombatPhase::EnemyDodge);

    // Simulate 6 seconds in small 20ms steps with hero standing still
    for (int i = 0; i < 300 && battle.isActive(); ++i) {
        battle.update(0.02f, Vec2{0.f, 0.f});
    }

    EXPECT_FALSE(fragileHero.isAlive());
    EXPECT_FALSE(battle.isActive());
    EXPECT_EQ(battle.getPhase(), CombatPhase::Ended);
    EXPECT_EQ(fragileHero.getExp(), 0);
}

TEST(CombatSystemTest, LevelsGainedIsZeroDuringBattleAndSetOnlyOnVictory) {
    Hero hero("Hero", Stats{.maxHp = 200, .attack = 70, .defense = 0, .speed = 20});
    Enemy miniBoss("MiniBoss", Stats{.maxHp = 100, .attack = 20, .defense = 20, .speed = 10}, 150);

    CombatSystem battle(hero, miniBoss);

    // First hit wounds enemy -> enters EnemyDodge, no EXP yet
    battle.attack();
    ASSERT_TRUE(battle.isActive());
    ASSERT_EQ(battle.getPhase(), CombatPhase::EnemyDodge);
    EXPECT_EQ(battle.getLevelsGained(), 0);
    EXPECT_EQ(hero.getLevel(), 1);
    EXPECT_EQ(hero.getExp(), 0);

    // Complete 10s dodge phase -> returns to PlayerTurn
    battle.update(10.0f, Vec2{0.f, 0.f});
    ASSERT_EQ(battle.getPhase(), CombatPhase::PlayerTurn);

    // Second hit defeats enemy -> 150 EXP -> 1 level gained and LEVEL UP in log
    battle.attack();
    EXPECT_FALSE(battle.isActive());
    EXPECT_EQ(battle.getPhase(), CombatPhase::Ended);
    EXPECT_FALSE(miniBoss.isAlive());
    EXPECT_EQ(battle.getLevelsGained(), 1);
    EXPECT_EQ(hero.getLevel(), 2);
    EXPECT_EQ(hero.getExp(), 50);
    EXPECT_NE(battle.getBattleLog().find("LEVEL UP"), std::string::npos);
}
