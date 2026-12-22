#include "entity.h"
#include <cmath>

std::vector<Entity> EntityList::scan() {
    std::vector<Entity> out;
    if (!mem_.attached()) return out;

    // Entity list pointer lives at (module base + offset).
    // The pointer itself points to an array of entity pointers.
    uintptr_t listField = mem_.base() + cfg_.offsetEntityList;
    uintptr_t listPtr   = mem_.read<uintptr_t>(listField);
    if (!listPtr) return out;

    int count = 0;
    if (cfg_.offsetEntityCount)
        count = mem_.read<int>(mem_.base() + cfg_.offsetEntityCount);
    if (count <= 0) count = 64; // fallback: walk up to 64 slots
    if (count > 512) count = 512;

    uintptr_t localPtr = cfg_.offsetLocalPlayer
        ? mem_.read<uintptr_t>(mem_.base() + cfg_.offsetLocalPlayer)
        : 0;

    for (int i = 0; i < count; ++i) {
        uintptr_t ent = mem_.read<uintptr_t>(listPtr + i * 8);
        if (!ent || ent == localPtr) continue;
        if (ent < 0x10000 || ent > 0x7FFFFFFFFFFF) continue;

        Entity e;
        e.address = ent;
        e.isLocal = (ent == localPtr);

        uintptr_t boneArr = mem_.read<uintptr_t>(ent + 0x160);
        if (!boneArr) continue;

        e.headWorld.x = mem_.read<float>(boneArr + cfg_.boneHead + 0);
        e.headWorld.y = mem_.read<float>(boneArr + cfg_.boneHead + 4);
        e.headWorld.z = mem_.read<float>(boneArr + cfg_.boneHead + 8);

        e.neckWorld.x = mem_.read<float>(boneArr + cfg_.boneNeck + 0);
        e.neckWorld.y = mem_.read<float>(boneArr + cfg_.boneNeck + 4);
        e.neckWorld.z = mem_.read<float>(boneArr + cfg_.boneNeck + 8);

        e.health = mem_.read<float>(ent + 0x1D8);

        if (e.headWorld.x == 0 && e.headWorld.y == 0 && e.headWorld.z == 0) continue;
        e.valid = true;
        out.push_back(e);
    }
    return out;
}

bool EntityList::readViewMatrix(Matrix4x4& out) {
    if (!mem_.attached()) return false;
    uintptr_t addr = mem_.base() + cfg_.offsetViewMatrix;
    return mem_.readRaw(addr, &out, sizeof(out));
}
