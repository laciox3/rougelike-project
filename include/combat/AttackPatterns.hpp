#pragma once

#include "combat/IAttackPattern.hpp"

class RainPattern : public IAttackPattern {
private:
    float spawnTimer_ = 0.f;
    int step_ = 0;

public:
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
    int shotIndex_ = 0;

public:
    void reset() override;
    void update(float dt, DodgeArena& arena) override;
};
