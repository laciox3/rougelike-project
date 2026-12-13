#pragma once

#include "Character.hpp"
#include "items/Ability.hpp"

#include <vector>
#include <memory>

class Hero : public Character {
private:
    int level_ = 1;
    int exp_ = 0;

    std::vector<std::unique_ptr<Ability>> abilities_; // 4 abilites for attacking
    static constexpr size_t MAX_ABILITIES = 4;

public:
    Hero(const std::string& name, const Stats& stats = {120, 15, 25, 8});

    int getLevel() const { return level_; }
    int getExp() const { return exp_; }
    void gainExp(int amount);

    int getMaxHp() const override { return BaseStats_.maxHp; }
    int getAttack() const override { return BaseStats_.attack; }
    int getDefense() const override { return BaseStats_.defense; }
    int getSpeed() const override { return BaseStats_.speed; }

    // abilities methods
    const std::vector<std::unique_ptr<Ability>>& getAbilities() const;
    Ability* getAbility(size_t index); // return ability index

    // TODO: implement abilitiy scrolls
    // methods for scrolls usage
    bool hasFreeAbilitySlot() const { return abilities_.size() < MAX_ABILITIES; }
    bool addAbility(std::unique_ptr<Ability> ability);
    bool replaceAbility(size_t index, std::unique_ptr<Ability> ability);
};