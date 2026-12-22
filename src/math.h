#pragma once
#include <cmath>

struct Vec3 { float x, y, z; };
struct Vec2 { float x, y; };

struct Matrix4x4 {
    float m[4][4];
};

inline Vec2 worldToScreen(const Vec3& pos, const Matrix4x4& vm, int width, int height) {
    float clipX = pos.x * vm.m[0][0] + pos.y * vm.m[0][1] + pos.z * vm.m[0][2] + vm.m[0][3];
    float clipY = pos.x * vm.m[1][0] + pos.y * vm.m[1][1] + pos.z * vm.m[1][2] + vm.m[1][3];
    float clipW = pos.x * vm.m[3][0] + pos.y * vm.m[3][1] + pos.z * vm.m[3][2] + vm.m[3][3];

    if (clipW < 0.01f) return { -1, -1 };

    float ndcX = clipX / clipW;
    float ndcY = clipY / clipW;

    Vec2 screen;
    screen.x = (width  / 2.0f) * (ndcX + 1.0f);
    screen.y = (height / 2.0f) * (1.0f - ndcY);
    return screen;
}

inline float smoothstep(float t) {
    return t * t * (3.0f - 2.0f * t);
}
