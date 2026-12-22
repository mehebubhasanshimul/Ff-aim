#include <windows.h>
#include <thread>
#include <atomic>
#include <cstdio>
#include "memory.h"
#include "scanner.h"
#include "config.h"
#include "entity.h"
#include "aimbot.h"
#include "trigger.h"
#include "overlay.h"

static std::atomic<bool> g_running{ true };

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int) {
    Config cfg;
    cfg.load("ff_aim.ini");

    Memory mem;
    bool attached = false;
    for (auto& name : cfg.processNames) {
        if (mem.attach(name)) { attached = true; break; }
    }
    if (!attached) {
        MessageBoxA(nullptr,
            "Could not attach to emulator process.\n"
            "Start BlueStacks / LDPlayer / Nox and Free Fire, then run again as admin.",
            "FF Aim", MB_OK | MB_ICONERROR);
        return 1;
    }

    // Auto-scan if offsets are zero
    if (cfg.offsetEntityList == 0) {
        Scanner scanner(mem);
        auto found = scanner.scan();
        if (found.entityList)   cfg.offsetEntityList = found.entityList - mem.base();
        if (found.viewMatrix)   cfg.offsetViewMatrix = found.viewMatrix - mem.base();
        if (!found.found) {
            MessageBoxA(nullptr,
                "Auto-scan did not find offsets for this game build.\n"
                "You can still use ff_aim.ini to set offsets manually.",
                "FF Aim", MB_OK | MB_ICONWARNING);
        } else {
            cfg.save("ff_aim.ini");
        }
    }

    EntityList list(mem, cfg);
    Aimbot aim(mem, cfg, list);
    Triggerbot trig(mem, cfg, list);

    Overlay overlay;
    if (!overlay.init(hInst)) {
        MessageBoxA(nullptr, "Overlay init failed", "FF Aim", MB_OK | MB_ICONERROR);
        return 1;
    }

    int sw = GetSystemMetrics(SM_CXSCREEN);
    int sh = GetSystemMetrics(SM_CYSCREEN);

    bool prevAimKey = false;
    bool prevTrigKey = false;

    MSG msg;
    while (g_running) {
        while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) g_running = false;
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }

        // Hotkeys — edge-triggered
        if (GetAsyncKeyState(cfg.keyToggleAim) & 0x8000)
            cfg.aimEnabled = !cfg.aimEnabled;
        if (GetAsyncKeyState(cfg.keyToggleTrigger) & 0x8000)
            cfg.triggerEnabled = !cfg.triggerEnabled;
        if (GetAsyncKeyState(cfg.keyReloadConfig) & 0x8000)
            cfg.load("ff_aim.ini");
        if (GetAsyncKeyState(cfg.keyQuit) & 0x8000)
            g_running = false;

        Matrix4x4 vm{};
        bool haveVm = list.readViewMatrix(vm);

        AimResult target{};
        if (haveVm) target = aim.findBest(vm, sw, sh);

        // Aim — hold key
        if (cfg.aimEnabled && (GetAsyncKeyState(cfg.aimKey) & 0x8000) && target.found)
            aim.aim(target, sw, sh);

        // Triggerbot — hold key
        if (cfg.triggerEnabled && haveVm &&
            (GetAsyncKeyState(cfg.triggerKey) & 0x8000) &&
            trig.shouldFire(vm, sw, sh))
            trig.fire();

        overlay.render(cfg, list.scan(), haveVm ? &vm : nullptr, target);
        std::this_thread::sleep_for(std::chrono::milliseconds(8));
    }

    overlay.shutdown();
    mem.detach();
    return 0;
}
