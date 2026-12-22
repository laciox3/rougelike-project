// AI generated unit tests by Antigravity

#include <gtest/gtest.h>
#include <memory>

#include "core/CombatSystem.hpp"
#include "entities/Enemies.hpp"
#include "entities/Hero.hpp"
#include "items/Abilities.hpp"
#include "items/AbilityScroll.hpp"
#include "items/Consumables.hpp"
#include "items/ILootFactory.hpp"
#include "items/Inventory.hpp"
#include "items/RandomLootFactory.hpp"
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
    EXPECT_TRUE(inv.addRelic(std::make_unique<BerserkerFang>()));

    EXPECT_FALSE(inv.hasFreeRelicSlot());
    EXPECT_EQ(inv.getRelics().size(), 4);

    // 4th relic should be rejected
    EXPECT_FALSE(inv.addRelic(std::make_unique<PoligonSlayer>()));
    EXPECT_EQ(inv.getRelics().size(), 4);

    // Invalid get / replace indices and nullptr
    EXPECT_EQ(inv.getRelic(4), nullptr);
    EXPECT_FALSE(inv.replaceRelic(4, std::make_unique<BerserkerFang>()));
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

// ==========================================
// 4. AbilityScroll & Polymorphic Item Collection / Swapping
// ==========================================

TEST(AbilityScrollTest, MetadataAndEmptyScrollAreHandledSafely) {
    AbilityScroll slashScroll(std::make_unique<Slash>());
    EXPECT_EQ(slashScroll.getType(), ItemType::AbilityScroll);
    EXPECT_EQ(slashScroll.getName(), "Scroll: Slash");
    EXPECT_EQ(slashScroll.getDescription(), "Deal 1,5 x attack");
    ASSERT_NE(slashScroll.getAbility(), nullptr);
    EXPECT_EQ(slashScroll.getAbility()->getName(), "Slash");

    Hero hero("Hero");
    AbilityScroll emptyScroll(nullptr);
    EXPECT_EQ(emptyScroll.getName(), "Empty Scroll");
    EXPECT_EQ(emptyScroll.getDescription(), "No ability");
    EXPECT_EQ(emptyScroll.getAbility(), nullptr);
    EXPECT_EQ(emptyScroll.tryCollect(hero), CollectResult::Failed);
    EXPECT_FALSE(emptyScroll.replaceSlot(hero, 1));
}

TEST(AbilityScrollTest, TryCollectAddsWhenFreeAndRequestsSwapWhenFullWithoutLosingAbility) {
    Hero hero("Hero");
    std::unique_ptr<Item> slashItem = std::make_unique<AbilityScroll>(std::make_unique<Slash>());

    EXPECT_EQ(slashItem->tryCollect(hero), CollectResult::Collected);
    ASSERT_EQ(hero.getAbilities().size(), 2);
    EXPECT_EQ(hero.getAbility(1)->getName(), "Slash");

    // Re-collecting an already consumed scroll should fail safely
    EXPECT_EQ(slashItem->tryCollect(hero), CollectResult::Failed);

    // Fill remaining ability slots (total 4)
    ASSERT_TRUE(hero.addAbility(std::make_unique<Drain>()));
    ASSERT_TRUE(hero.addAbility(std::make_unique<Slash>()));
    ASSERT_FALSE(hero.hasFreeAbilitySlot());

    // When full, scroll must return NeedsAbilitySwap and keep its ability intact
    auto healScroll = std::make_unique<AbilityScroll>(std::make_unique<Heal>());
    EXPECT_EQ(healScroll->tryCollect(hero), CollectResult::NeedsAbilitySwap);
    ASSERT_NE(healScroll->getAbility(), nullptr);
    EXPECT_EQ(healScroll->getAbility()->getName(), "Heal");
}

TEST(AbilityScrollTest, ReplaceSlotProtectsBasicAttackAndPreservesAbilityOnInvalidIndex) {
    Hero hero("Hero");
    hero.addAbility(std::make_unique<Slash>());
    hero.addAbility(std::make_unique<Drain>());
    hero.addAbility(std::make_unique<Slash>());

    AbilityScroll healScroll(std::make_unique<Heal>());

    // Slot 0 (Basic Attack) is locked -> rejected, scroll keeps its ability
    EXPECT_FALSE(healScroll.replaceSlot(hero, 0));
    EXPECT_EQ(hero.getAbility(0)->getName(), "Basic Attack");
    ASSERT_NE(healScroll.getAbility(), nullptr);

    // Out-of-bounds index -> rejected, scroll keeps its ability
    EXPECT_FALSE(healScroll.replaceSlot(hero, 10));
    ASSERT_NE(healScroll.getAbility(), nullptr);

    // Valid slot (index 2) -> replaced successfully and scroll becomes empty
    EXPECT_TRUE(healScroll.replaceSlot(hero, 2));
    EXPECT_EQ(hero.getAbility(2)->getName(), "Heal");
    EXPECT_EQ(healScroll.getAbility(), nullptr);
    EXPECT_FALSE(healScroll.replaceSlot(hero, 1));
}

TEST(PolymorphicItemTest, RelicTryCollectAndReplaceSlotWorkThroughItemBase) {
    Hero hero("Hero"); // base: 120 HP, 15 ATK, 25 DEF, 8 SPD

    std::unique_ptr<Item> r1 = std::make_unique<RubyHeart>();
    std::unique_ptr<Item> r2 = std::make_unique<IronRing>();
    std::unique_ptr<Item> r3 = std::make_unique<SwiftBoots>();
    std::unique_ptr<Item> r4 = std::make_unique<BerserkerFang>();

    EXPECT_EQ(r1->getType(), ItemType::Relic);
    EXPECT_EQ(r1->tryCollect(hero), CollectResult::Collected);
    EXPECT_EQ(r2->tryCollect(hero), CollectResult::Collected);
    EXPECT_EQ(r3->tryCollect(hero), CollectResult::Collected);
    EXPECT_EQ(r4->tryCollect(hero), CollectResult::Collected);
    EXPECT_FALSE(hero.hasFreeRelicSlot());
    ASSERT_EQ(hero.getMaxHp(), 150);
    ASSERT_EQ(hero.getHp(), 150);

    // 5th relic requests swap
    std::unique_ptr<Item> r5 = std::make_unique<PoligonSlayer>();
    EXPECT_EQ(r5->tryCollect(hero), CollectResult::NeedsRelicSwap);

    // Invalid slot fails, valid slot 0 replaces RubyHeart and clamps HP to 120
    EXPECT_FALSE(r5->replaceSlot(hero, 4));
    EXPECT_TRUE(r5->replaceSlot(hero, 0));
    EXPECT_EQ(hero.getMaxHp(), 120);
    EXPECT_EQ(hero.getHp(), 120);
    EXPECT_EQ(hero.getAttack(), 15 + 10 + 777);
}

TEST(PolymorphicItemTest, ConsumableTryCollectCloneAndReplaceSlotWorkThroughItemBase) {
    Hero hero("Hero", Stats{.maxHp = 100, .attack = 15, .defense = 0, .speed = 10});
    hero.addAbility(std::make_unique<Slash>());

    std::unique_ptr<Item> c1 = std::make_unique<HealthPotion>();
    std::unique_ptr<Item> c2 = std::make_unique<Ether>();
    std::unique_ptr<Item> c3 = std::make_unique<HealthPotion>();
    std::unique_ptr<Item> c4 = std::make_unique<HealthPotion>();

    EXPECT_EQ(c1->getType(), ItemType::Consumable);
    EXPECT_EQ(c1->tryCollect(hero), CollectResult::Collected);
    EXPECT_EQ(c2->tryCollect(hero), CollectResult::Collected);
    EXPECT_EQ(c3->tryCollect(hero), CollectResult::Collected);
    EXPECT_EQ(c4->tryCollect(hero), CollectResult::Collected);
    EXPECT_FALSE(hero.hasFreeConsumableSlot());

    // Verify clone preserved concrete subclass types and behavior
    ASSERT_EQ(hero.getConsumable(0)->getName(), "Health Potion");
    ASSERT_EQ(hero.getConsumable(1)->getName(), "Ether");
    hero.takeDamage(50);
    EXPECT_TRUE(hero.getConsumable(0)->canUse(hero));
    EXPECT_FALSE(hero.getConsumable(1)->canUse(hero));

    // 5th consumable requests swap
    std::unique_ptr<Item> c5 = std::make_unique<Ether>();
    EXPECT_EQ(c5->tryCollect(hero), CollectResult::NeedsConsumableSwap);

    // Invalid slot fails, valid slot 0 replaces HealthPotion with Ether
    EXPECT_FALSE(c5->replaceSlot(hero, 4));
    EXPECT_TRUE(c5->replaceSlot(hero, 0));
    EXPECT_EQ(hero.getConsumable(0)->getName(), "Ether");
}

TEST(InventoryTest, ReplaceConsumableReplacesValidSlotAndRejectsInvalid) {
    Hero hero("Hero");
    hero.addConsumable(std::make_unique<HealthPotion>());
    ASSERT_EQ(hero.getConsumable(0)->getName(), "Health Potion");

    EXPECT_FALSE(hero.replaceConsumable(0, nullptr));
    EXPECT_FALSE(hero.replaceConsumable(3, std::make_unique<Ether>()));
    EXPECT_EQ(hero.getConsumable(0)->getName(), "Health Potion");

    EXPECT_TRUE(hero.replaceConsumable(0, std::make_unique<Ether>()));
    EXPECT_EQ(hero.getConsumable(0)->getName(), "Ether");
}

// ==========================================
// 5. RandomLootFactory (ILootFactory) Tests
// ==========================================

TEST(LootFactoryTest, DeterministicSeedProducesReproducibleSequence) {
    std::unique_ptr<ILootFactory> factoryA = std::make_unique<RandomLootFactory>(42);
    std::unique_ptr<ILootFactory> factoryB = std::make_unique<RandomLootFactory>(42);

    for (int i = 0; i < 10; ++i) {
        EXPECT_EQ(factoryA->createRandomScroll()->getName(), factoryB->createRandomScroll()->getName());
        EXPECT_EQ(factoryA->createRandomRelic()->getName(), factoryB->createRandomRelic()->getName());
        EXPECT_EQ(factoryA->createRandomConsumable()->getName(), factoryB->createRandomConsumable()->getName());
    }
}

TEST(LootFactoryTest, CreatesValidItemsOfExpectedTypesAndBossGuaranteedRelic) {
    std::unique_ptr<ILootFactory> factory = std::make_unique<RandomLootFactory>(12345);

    bool sawNullDrop = false;
    bool sawConsumableDrop = false;

    for (int i = 0; i < 40; ++i) {
        auto scroll = factory->createRandomScroll();
        ASSERT_NE(scroll, nullptr);
        EXPECT_EQ(scroll->getType(), ItemType::AbilityScroll);

        auto relic = factory->createRandomRelic();
        ASSERT_NE(relic, nullptr);
        EXPECT_EQ(relic->getType(), ItemType::Relic);

        auto consumable = factory->createRandomConsumable();
        ASSERT_NE(consumable, nullptr);
        EXPECT_EQ(consumable->getType(), ItemType::Consumable);

        // Boss drop (dropsRelic = true) always returns a Relic
        auto bossDrop = factory->createEnemyDrop(true);
        ASSERT_NE(bossDrop, nullptr);
        EXPECT_EQ(bossDrop->getType(), ItemType::Relic);

        // Regular enemy drop returns either nullptr or a Consumable
        auto enemyDrop = factory->createEnemyDrop(false);
        if (enemyDrop == nullptr) {
            sawNullDrop = true;
        } else {
            sawConsumableDrop = true;
            EXPECT_EQ(enemyDrop->getType(), ItemType::Consumable);
        }
    }

    EXPECT_TRUE(sawNullDrop);
    EXPECT_TRUE(sawConsumableDrop);
}
