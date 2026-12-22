#pragma once
#include "entity.h"
#include "math.h"

struct AimResult {
    bool  found     = false;
    Vec2  targetScreen{};
    Vec3  targetWorld{};
    float screenDist = 0.0f;
};

class Aimbot {
public:
    Aimbot(Memory& mem, Config& cfg, EntityList& list)
        : mem_(mem), cfg_(cfg), list_(list) {}

    AimResult findBest(const Matrix4x4& vm, int screenW, int screenH);
    void aim(const AimResult& r, int screenW, int screenH);

private:
    Memory&     mem_;
    Config&     cfg_;
    EntityList& list_;
};
