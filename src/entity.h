#pragma once
#include "memory.h"
#include "math.h"
#include "config.h"
#include <vector>

struct Entity {
    uintptr_t address = 0;
    Vec3 headWorld{};
    Vec3 neckWorld{};
    float health = 100.0f;
    bool  valid  = false;
    bool  isLocal = false;
};

class EntityList {
public:
    EntityList(Memory& mem, Config& cfg) : mem_(mem), cfg_(cfg) {}

    std::vector<Entity> scan();
    bool readViewMatrix(Matrix4x4& out);

private:
    Memory& mem_;
    Config& cfg_;
};
