#pragma once
#include "entity.h"
#include "math.h"

class Triggerbot {
public:
    Triggerbot(Memory& mem, Config& cfg, EntityList& list)
        : mem_(mem), cfg_(cfg), list_(list) {}

    bool shouldFire(const Matrix4x4& vm, int screenW, int screenH);
    void fire();

private:
    Memory&     mem_;
    Config&     cfg_;
    EntityList& list_;
};
