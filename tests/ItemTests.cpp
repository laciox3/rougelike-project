// AI generated unit tests by Antigravity

#include <gtest/gtest.h>
#include <memory>

#include "core/CombatSystem.hpp"
#include "entities/Enemies.hpp"
#include "entities/Hero.hpp"
#include "items/Abilities.hpp"
#include "items/Consumables.hpp"
#include "items/Inventory.hpp"
#include "items/Relics.hpp"

// ==========================================
// 1. Relics & Hero Stat Bonuses
// ==========================================

TEST(RelicTest, ConcreteRelicsHaveExpectedStatsAndMetadata) {
    IronRing ring;
    SwiftBoots boots;
    RubyHeart heart;
    BerserkerFang fang;

    EXPECT_EQ(ring.getName(), "Iron ring");
    EXPECT_EQ(ring.getBonusStats().defense, 10);
    EXPECT_EQ(ring.getBonusStats().attack, 0);

    EXPECT_EQ(boots.getName(), "Swift Boots");
    EXPECT_EQ(boots.getBonusStats().speed, 10);

    EXPECT_EQ(heart.getName(), "Ruby Heart");
    EXPECT_EQ(heart.getBonusStats().maxHp, 30);

    EXPECT_EQ(fang.getName(), "Berserker Fang");
    EXPECT_EQ(fang.getBonusStats().attack, 10);
    EXPECT_EQ(fang.getBonusStats().defense, -5);
}

TEST(HeroRelicTest, AddingRelicsUpdatesEffectiveStatsAndRaisesCurrentHpWithMaxHp) {
    Hero hero("Hero"); // base: 120 HP, 15 ATK, 25 DEF, 8 SPD

    EXPECT_TRUE(hero.addRelic(std::make_unique<RubyHeart>()));
    EXPECT_EQ(hero.getMaxHp(), 150);
    EXPECT_EQ(hero.getHp(), 150);

    EXPECT_TRUE(hero.addRelic(std::make_unique<IronRing>()));
    EXPECT_TRUE(hero.addRelic(std::make_unique<BerserkerFang>()));

    // Total bonuses: +30 HP, +10 ATK, (+10 - 5 = +5) DEF, +0 SPD
    EXPECT_EQ(hero.getMaxHp(), 150);
    EXPECT_EQ(hero.getAttack(), 25);
    EXPECT_EQ(hero.getDefense(), 30);
    EXPECT_EQ(hero.getSpeed(), 8);
}

TEST(HeroRelicTest, AddingMaxHpRelicWhileWoundedHealsOnlyByMaxHpIncrease) {
    Hero hero("Hero", Stats{.maxHp = 100, .attack = 15, .defense = 0, .speed = 10});
    hero.takeDamage(40);
    ASSERT_EQ(hero.getHp(), 60);

    EXPECT_TRUE(hero.addRelic(std::make_unique<RubyHeart>())); // +30 maxHp

    EXPECT_EQ(hero.getMaxHp(), 130);
    EXPECT_EQ(hero.getHp(), 90);
}

TEST(HeroRelicTest, ReplacingMaxHpRelicClampsCurrentHpToNewMaxHp) {
    Hero hero("Hero"); // 120/120
    ASSERT_TRUE(hero.addRelic(std::make_unique<RubyHeart>()));
    ASSERT_EQ(hero.getMaxHp(), 150);
    ASSERT_EQ(hero.getHp(), 150);

    // Replace RubyHeart with IronRing -> maxHp drops back to 120, currentHp must clamp to 120
    EXPECT_TRUE(hero.replaceRelic(0, std::make_unique<IronRing>()));
    EXPECT_EQ(hero.getMaxHp(), 120);
    EXPECT_EQ(hero.getHp(), 120);
    EXPECT_EQ(hero.getDefense(), 35);
}

TEST(HeroRelicTest, NegativeTotalDefenseIsClampedToZeroWhenTakingDamage) {
    Hero hero("Hero", Stats{.maxHp = 100, .attack = 10, .defense = 2, .speed = 10});
    hero.addRelic(std::make_unique<BerserkerFang>()); // defense becomes -3
    ASSERT_LT(hero.getDefense(), 0);

    // Clamped to 0 defense -> takes exact raw damage (20), not amplified or dividing by zero
    int dealt = hero.takeDamage(20);
    EXPECT_EQ(dealt, 20);
    EXPECT_EQ(hero.getHp(), 80);
}

TEST(InventoryTest, EnforcesRelicSlotLimitAndRejectsInvalidOperations) {
    Inventory inv;

    EXPECT_TRUE(inv.hasFreeRelicSlot());
    EXPECT_FALSE(inv.addRelic(nullptr));

    EXPECT_TRUE(inv.addRelic(std::make_unique<IronRing>()));
    EXPECT_TRUE(inv.addRelic(std::make_unique<SwiftBoots>()));
    EXPECT_TRUE(inv.addRelic(std::make_unique<RubyHeart>()));

    EXPECT_FALSE(inv.hasFreeRelicSlot());
    EXPECT_EQ(inv.getRelics().size(), 3);

    // 4th relic should be rejected
    EXPECT_FALSE(inv.addRelic(std::make_unique<BerserkerFang>()));
    EXPECT_EQ(inv.getRelics().size(), 3);

    // Invalid get / replace indices and nullptr
    EXPECT_EQ(inv.getRelic(3), nullptr);
    EXPECT_FALSE(inv.replaceRelic(3, std::make_unique<BerserkerFang>()));
    EXPECT_FALSE(inv.replaceRelic(0, nullptr));
    EXPECT_NE(inv.getRelic(0), nullptr);
    EXPECT_EQ(inv.getRelic(0)->getName(), "Iron ring");
}

// ==========================================
// 2. Consumables & Inventory Management
// ==========================================

TEST(ConsumableTest, HealthPotionCanUseOnlyWhenDamagedAndHealsUpToMaxHp) {
    Hero hero("Hero", Stats{.maxHp = 100, .attack = 15, .defense = 0, .speed = 10});
    HealthPotion potion;

    // Full HP -> cannot use
    EXPECT_FALSE(potion.canUse(hero));

    // Damaged by 60 -> heals 40 (40 -> 80)
    hero.takeDamage(60);
    ASSERT_EQ(hero.getHp(), 40);
    EXPECT_TRUE(potion.canUse(hero));

    std::string log = potion.use(hero);
    EXPECT_EQ(hero.getHp(), 80);
    EXPECT_NE(log.find("Health Potion"), std::string::npos);
    EXPECT_NE(log.find("40"), std::string::npos);

    // Damaged by 20 -> heals only remaining 20 (clamped to 100)
    std::string secondLog = potion.use(hero);
    EXPECT_EQ(hero.getHp(), 100);
    EXPECT_NE(secondLog.find("20"), std::string::npos);
}

TEST(ConsumableTest, EtherCanUseOnlyWhenFiniteAbilityLacksPPAndRestoresAll) {
    Hero hero("Hero");
    Goblin goblin;
    Ether ether;

    // Only BasicAttack (infinite PP) -> cannot use
    EXPECT_FALSE(ether.canUse(hero));

    hero.addAbility(std::make_unique<Slash>());
    hero.addAbility(std::make_unique<Heal>());

    // All abilities at full PP -> cannot use
    EXPECT_FALSE(ether.canUse(hero));

    // Spend PP on both abilities
    hero.getAbility(1)->use(hero, goblin);
    hero.getAbility(2)->use(hero, goblin);
    ASSERT_LT(hero.getAbility(1)->getCurPP(), hero.getAbility(1)->getMaxPP());
    ASSERT_LT(hero.getAbility(2)->getCurPP(), hero.getAbility(2)->getMaxPP());

    EXPECT_TRUE(ether.canUse(hero));

    std::string log = ether.use(hero);
    EXPECT_EQ(hero.getAbility(0)->getCurPP(), -1);
    EXPECT_EQ(hero.getAbility(1)->getCurPP(), hero.getAbility(1)->getMaxPP());
    EXPECT_EQ(hero.getAbility(2)->getCurPP(), hero.getAbility(2)->getMaxPP());
    EXPECT_FALSE(ether.canUse(hero));
    EXPECT_NE(log.find("Ether"), std::string::npos);
}

TEST(InventoryTest, EnforcesConsumableSlotLimitAndHandlesRemoval) {
    Inventory inv;

    EXPECT_TRUE(inv.hasFreeConsumableSlot());
    EXPECT_FALSE(inv.addConsumable(nullptr));

    EXPECT_TRUE(inv.addConsumable(std::make_unique<HealthPotion>()));
    EXPECT_TRUE(inv.addConsumable(std::make_unique<Ether>()));
    EXPECT_TRUE(inv.addConsumable(std::make_unique<HealthPotion>()));
    EXPECT_TRUE(inv.addConsumable(std::make_unique<Ether>()));

    EXPECT_FALSE(inv.hasFreeConsumableSlot());
    EXPECT_EQ(inv.getConsumables().size(), 4);

    // 5th consumable should be rejected
    EXPECT_FALSE(inv.addConsumable(std::make_unique<HealthPotion>()));
    EXPECT_EQ(inv.getConsumables().size(), 4);

    // Out-of-bounds checks
    EXPECT_EQ(inv.getConsumable(4), nullptr);
    EXPECT_FALSE(inv.removeConsumable(4));

    // Valid removal frees a slot and shifts remaining items
    EXPECT_TRUE(inv.removeConsumable(0));
    EXPECT_EQ(inv.getConsumables().size(), 3);
    EXPECT_TRUE(inv.hasFreeConsumableSlot());
    EXPECT_EQ(inv.getConsumable(0)->getName(), "Ether");
}

// ==========================================
// 3. CombatSystem Integration with Inventory
// ==========================================

TEST(CombatInventoryTest, UsingHealthPotionHealsRemovesItemAndTriggersEnemyTurn) {
    Hero hero("Hero", Stats{.maxHp = 100, .attack = 15, .defense = 0, .speed = 10});
    hero.takeDamage(50); // 50/100 HP
    hero.addConsumable(std::make_unique<HealthPotion>());
    Goblin goblin; // attack = 12 (against 0 defense -> deals 12 dmg)

    CombatSystem battle(hero, goblin);
    battle.setMenuState(CombatMenuState::InventorySelect);

    battle.useConsumable(0);

    // Healed +40 (50 -> 90), then Goblin dealt 12 (90 -> 78)
    EXPECT_EQ(hero.getHp(), 78);
    EXPECT_TRUE(hero.getInventory().getConsumables().empty());
    EXPECT_EQ(battle.getMenuState(), CombatMenuState::Main);
    EXPECT_NE(battle.getBattleLog().find("Health Potion"), std::string::npos);
    EXPECT_NE(battle.getBattleLog().find("Enemy attacked"), std::string::npos);
}

TEST(CombatInventoryTest, UsingEtherRestoresPPRemovesItemAndTriggersEnemyTurn) {
    Hero hero("Hero", Stats{.maxHp = 100, .attack = 15, .defense = 0, .speed = 10});
    hero.addAbility(std::make_unique<Slash>());
    hero.addConsumable(std::make_unique<Ether>());
    Goblin goblin;

    hero.getAbility(1)->use(hero, goblin);
    ASSERT_EQ(hero.getAbility(1)->getCurPP(), 14);

    CombatSystem battle(hero, goblin);
    battle.setMenuState(CombatMenuState::InventorySelect);

    int hpBefore = hero.getHp();
    battle.useConsumable(0);

    EXPECT_EQ(hero.getAbility(1)->getCurPP(), 15);
    EXPECT_TRUE(hero.getInventory().getConsumables().empty());
    EXPECT_LT(hero.getHp(), hpBefore);
    EXPECT_EQ(battle.getMenuState(), CombatMenuState::Main);
}

TEST(CombatInventoryTest, UnusableConsumableDoesNotSpendTurnOrRemoveItem) {
    Hero hero("Hero"); // Full HP
    hero.addConsumable(std::make_unique<HealthPotion>());
    Goblin goblin;

    CombatSystem battle(hero, goblin);
    battle.setMenuState(CombatMenuState::InventorySelect);

    battle.useConsumable(0);

    EXPECT_EQ(hero.getHp(), hero.getMaxHp());
    EXPECT_EQ(hero.getInventory().getConsumables().size(), 1);
    EXPECT_EQ(battle.getMenuState(), CombatMenuState::InventorySelect);
    EXPECT_NE(battle.getBattleLog().find("cant use"), std::string::npos);
}

TEST(CombatInventoryTest, SetMenuStateUpdatesBattleLogForInventoryStates) {
    Hero hero("Hero");
    Goblin goblin;
    CombatSystem battle(hero, goblin);

    // Empty inventory message
    battle.setMenuState(CombatMenuState::InventorySelect);
    EXPECT_EQ(battle.getMenuState(), CombatMenuState::InventorySelect);
    EXPECT_NE(battle.getBattleLog().find("empty"), std::string::npos);

    // Non-empty inventory message
    hero.addConsumable(std::make_unique<HealthPotion>());
    battle.setMenuState(CombatMenuState::InventorySelect);
    EXPECT_NE(battle.getBattleLog().find("item"), std::string::npos);
}
