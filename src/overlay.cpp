#include "overlay.h"
#include <cstdio>
#include <cstring>

static LRESULT CALLBACK wndProc(HWND h, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_DESTROY) { PostQuitMessage(0); return 0; }
    return DefWindowProc(h, m, w, l);
}

bool Overlay::init(HINSTANCE hInst) {
    WNDCLASSA wc{};
    wc.lpfnWndProc   = wndProc;
    wc.hInstance     = hInst;
    wc.lpszClassName = "FFOverlay";
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    RegisterClassA(&wc);

    w_ = GetSystemMetrics(SM_CXSCREEN);
    h_ = GetSystemMetrics(SM_CYSCREEN);

    hwnd_ = CreateWindowExA(
        WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST,
        "FFOverlay", "FF Aim",
        WS_POPUP, 0, 0, w_, h_,
        nullptr, nullptr, hInst, nullptr);

    if (!hwnd_) return false;
    SetLayeredWindowAttributes(hwnd_, RGB(0, 0, 0), 0, LWA_COLORKEY);
    ShowWindow(hwnd_, SW_SHOW);
    dc_ = GetDC(hwnd_);
    return true;
}

void Overlay::render(const Config& cfg,
                     const std::vector<Entity>& entities,
                     const Matrix4x4* vm,
                     const AimResult& target) {
    if (!dc_) return;

    RECT r{ 0, 0, w_, h_ };
    HBRUSH bg = CreateSolidBrush(RGB(0, 0, 0));
    FillRect(dc_, &r, bg);
    DeleteObject(bg);

    // FOV circle
    if (cfg.drawFov) {
        HPEN pen = CreatePen(PS_SOLID, 1, RGB(0, 255, 0));
        SelectObject(dc_, pen);
        SelectObject(dc_, GetStockObject(NULL_BRUSH));
        Ellipse(dc_, w_ / 2 - (int)cfg.aimFov, h_ / 2 - (int)cfg.aimFov,
                     w_ / 2 + (int)cfg.aimFov, h_ / 2 + (int)cfg.aimFov);
        DeleteObject(pen);
    }

    // Snaplines
    if (cfg.drawSnapline && vm) {
        HPEN pen = CreatePen(PS_SOLID, 1, RGB(255, 80, 80));
        SelectObject(dc_, pen);
        for (const auto& e : entities) {
            if (!e.valid || e.isLocal) continue;
            Vec2 s = worldToScreen(e.headWorld, *vm, w_, h_);
            if (s.x < 0) continue;
            MoveToEx(dc_, w_ / 2, 0, nullptr);
            LineTo(dc_, (int)s.x, (int)s.y);
        }
        DeleteObject(pen);
    }

    // Target indicator
    if (target.found) {
        HPEN pen = CreatePen(PS_SOLID, 2, RGB(255, 255, 0));
        SelectObject(dc_, pen);
        int tx = (int)target.targetScreen.x;
        int ty = (int)target.targetScreen.y;
        MoveToEx(dc_, tx - 12, ty, nullptr);
        LineTo(dc_, tx + 12, ty);
        MoveToEx(dc_, tx, ty - 12, nullptr);
        LineTo(dc_, tx, ty + 12);
        DeleteObject(pen);
    }

    // Panel
    if (cfg.drawPanel) {
        SetBkMode(dc_, TRANSPARENT);
        SetTextColor(dc_, RGB(0, 255, 0));
        char buf[256];
        snprintf(buf, sizeof(buf),
                 "FF Aim | aim=%d trig=%d fov=%.0f sm=%.1f tgt=%d | list=0x%llX vm=0x%llX",
                 cfg.aimEnabled ? 1 : 0,
                 cfg.triggerEnabled ? 1 : 0,
                 cfg.aimFov, cfg.aimSmooth,
                 target.found ? 1 : 0,
                 (unsigned long long)cfg.offsetEntityList,
                 (unsigned long long)cfg.offsetViewMatrix);
        TextOutA(dc_, 40, 40, buf, (int)strlen(buf));
    }

    GdiFlush();
}

void Overlay::shutdown() {
    if (dc_)   { ReleaseDC(hwnd_, dc_); dc_ = nullptr; }
    if (hwnd_) { DestroyWindow(hwnd_); hwnd_ = nullptr; }
}
