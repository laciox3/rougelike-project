#pragma once

#include "combat/IAttackPattern.hpp"

#include <random>

class RainPattern : public IAttackPattern {
private:
    float spawnTimer_ = 0.f;
    std::mt19937 rng_;

public:
    RainPattern() : rng_(std::random_device{}()) {}
    explicit RainPattern(unsigned int seed) : rng_(seed) {}

    void reset() override;
    void update(float dt, DodgeArena& arena) override;
};

class SideWavePattern : public IAttackPattern {
private:
    float spawnTimer_ = 0.f;
    int waveIndex_ = 0;

public:
    void reset() override;
    void update(float dt, DodgeArena& arena) override;
};

class AimedBurstPattern : public IAttackPattern {
private:
    float spawnTimer_ = 0.f;
    std::mt19937 rng_;

public:
    AimedBurstPattern() : rng_(std::random_device{}()) {}
    explicit AimedBurstPattern(unsigned int seed) : rng_(seed) {}

    void reset() override;
    void update(float dt, DodgeArena& arena) override;
};
