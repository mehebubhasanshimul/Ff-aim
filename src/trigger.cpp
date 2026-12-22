#include "trigger.h"
#include <windows.h>
#include <cmath>

bool Triggerbot::shouldFire(const Matrix4x4& vm, int screenW, int screenH) {
    auto enemies = list_.scan();
    float cx = screenW / 2.0f;
    float cy = screenH / 2.0f;

    for (const auto& e : enemies) {
        if (!e.valid || e.isLocal) continue;
        Vec2 screen = worldToScreen(e.headWorld, vm, screenW, screenH);
        if (screen.x < 0) continue;
        float dx = screen.x - cx;
        float dy = screen.y - cy;
        if (std::sqrt(dx * dx + dy * dy) <= cfg_.triggerFov) return true;
    }
    return false;
}

void Triggerbot::fire() {
    INPUT in{};
    in.type = INPUT_MOUSE;
    in.mi.dwFlags = MOUSEEVENTF_LEFTDOWN;
    SendInput(1, &in, sizeof(in));
    Sleep(30);
    in.mi.dwFlags = MOUSEEVENTF_LEFTUP;
    SendInput(1, &in, sizeof(in));
}
