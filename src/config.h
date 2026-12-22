#pragma once
#include <string>
#include <cstdint>
#include <vector>

struct Config {
    // process names to try attaching to
    std::vector<std::string> processNames = {
        "HD-Player.exe",       // BlueStacks
        "LdVBoxHeadless.exe",  // LDPlayer
        "Nox.exe",             // Nox
    };

    // ---- offsets (0 = auto-scan) ----
    uintptr_t offsetEntityList   = 0;
    uintptr_t offsetEntityCount  = 0;
    uintptr_t offsetViewMatrix   = 0;
    uintptr_t offsetLocalPlayer  = 0;
    int       boneHead           = 0x1A8;
    int       boneNeck           = 0x1AC;

    // ---- aim ----
    bool  aimEnabled   = false;
    float aimFov       = 120.0f;
    float aimSmooth    = 4.0f;
    float aimMaxStep   = 40.0f;
    int   aimKey       = 0x02;    // VK_RBUTTON
    bool  headshotOnly = true;
    bool  humanize     = true;

    // ---- triggerbot ----
    bool  triggerEnabled = false;
    int   triggerKey     = 0x06;  // VK_XBUTTON2
    float triggerFov     = 12.0f;

    // ---- overlay ----
    bool  drawFov      = true;
    bool  drawSnapline = false;
    bool  drawPanel    = true;

    // ---- hotkeys ----
    int keyToggleAim     = 0x70; // F1
    int keyToggleTrigger = 0x71; // F2
    int keyReloadConfig  = 0x72; // F3
    int keyQuit          = 0x73; // F4

    void load(const std::string& path);
    void save(const std::string& path) const;
};
