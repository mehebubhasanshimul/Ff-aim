#include "aimbot.h"
#include <windows.h>
#include <cmath>

AimResult Aimbot::findBest(const Matrix4x4& vm, int screenW, int screenH) {
    AimResult best;

    auto enemies = list_.scan();
    float cx = screenW / 2.0f;
    float cy = screenH / 2.0f;

    for (const auto& e : enemies) {
        if (!e.valid || e.isLocal) continue;

        Vec3 aimPoint = cfg_.headshotOnly ? e.headWorld : e.neckWorld;
        Vec2 screen   = worldToScreen(aimPoint, vm, screenW, screenH);
        if (screen.x < 0) continue;

        float dx = screen.x - cx;
        float dy = screen.y - cy;
        float sd = std::sqrt(dx * dx + dy * dy);
        if (sd > cfg_.aimFov) continue;

        if (!best.found || sd < best.screenDist) {
            best.found        = true;
            best.screenDist   = sd;
            best.targetScreen = screen;
            best.targetWorld  = aimPoint;
        }
    }
    return best;
}

void Aimbot::aim(const AimResult& r, int screenW, int screenH) {
    if (!r.found) return;

    float cx = screenW / 2.0f;
    float cy = screenH / 2.0f;

    float dx = r.targetScreen.x - cx;
    float dy = r.targetScreen.y - cy;

    float factor = 1.0f / std::max(1.0f, cfg_.aimSmooth);
    if (cfg_.humanize) {
        float t = std::min(1.0f, 1.0f / cfg_.aimSmooth);
        factor = smoothstep(t);
    }

    float stepX = dx * factor;
    float stepY = dy * factor;

    float mag = std::sqrt(stepX * stepX + stepY * stepY);
    if (mag > cfg_.aimMaxStep && mag > 0.0f) {
        stepX = stepX / mag * cfg_.aimMaxStep;
        stepY = stepY / mag * cfg_.aimMaxStep;
    }

    INPUT in{};
    in.type = INPUT_MOUSE;
    in.mi.dx = (LONG)stepX;
    in.mi.dy = (LONG)stepY;
    in.mi.dwFlags = MOUSEEVENTF_MOVE;
    SendInput(1, &in, sizeof(in));
}
