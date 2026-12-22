#pragma once
#include <windows.h>
#include <vector>
#include "config.h"
#include "entity.h"
#include "math.h"
#include "aimbot.h"

class Overlay {
public:
    bool init(HINSTANCE hInst);
    void render(const Config& cfg,
                const std::vector<Entity>& entities,
                const Matrix4x4* vm,
                const AimResult& target);
    void shutdown();

    HWND hwnd() const { return hwnd_; }
    HDC  dc()   const { return dc_; }

private:
    HWND hwnd_ = nullptr;
    HDC  dc_   = nullptr;
    int  w_ = 0, h_ = 0;
};
