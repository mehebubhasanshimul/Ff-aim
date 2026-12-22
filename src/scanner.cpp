#include "scanner.h"
#include <cstring>
#include <algorithm>
#include <atomic>
#include <thread>

// AOB signature scan helpers ------------------------------------------------

static bool matchAt(const uint8_t* data, const std::vector<uint8_t>& pat,
                    const std::string& mask, size_t offset) {
    for (size_t i = 0; i < pat.size(); ++i) {
        if (mask[i] == 'x' && data[offset + i] != pat[i]) return false;
    }
    return true;
}

std::vector<uintptr_t> Scanner::findPattern(const std::vector<uint8_t>& pattern,
                                            const std::string& mask) {
    std::vector<uintptr_t> hits;
    if (!mem_.attached() || mem_.base() == 0 || mem_.size() == 0) return hits;
    if (pattern.empty() || pattern.size() != mask.size()) return hits;

    const size_t CHUNK = 4 * 1024 * 1024;
    std::vector<uint8_t> buf(CHUNK);

    uintptr_t start = mem_.base();
    uintptr_t end   = mem_.base() + mem_.size();

    for (uintptr_t addr = start; addr < end; addr += CHUNK) {
        size_t toRead = (size_t)std::min<uintptr_t>(CHUNK, end - addr);
        if (!mem_.readRaw(addr, buf.data(), toRead)) continue;

        if (toRead < pattern.size()) continue;

        for (size_t i = 0; i + pattern.size() <= toRead; ++i) {
            if (matchAt(buf.data(), pattern, mask, i)) {
                hits.push_back(addr + i);
                if (hits.size() > 64) return hits; // cap
            }
        }
    }
    return hits;
}

// Known Free Fire emulator signatures ---------------------------------------
//
// These are AOB signatures for common Free Fire builds running inside
// BlueStacks / LDPlayer. They locate the pointer chain addresses, not
// the raw entity data itself. If Garena patches the code, these will stop
// matching — that's what the .ini override is for.

struct PatternDef {
    const char* name;
    std::vector<uint8_t> bytes;
    std::string mask;
    int relOffset; // offset from match to the actual pointer
};

FoundOffsets Scanner::scan() {
    FoundOffsets out;

    // Pattern: standard EntityList pointer reference.
    // mov rax, [rip+xxxxxxxx]  (entity list base load)
    // Followed by test rax, rax / jz.
    // The immediate after the opcode is the pointer offset.
    std::vector<uint8_t> entityListPat = { 0x48, 0x8B, 0x05, 0x00, 0x00, 0x00, 0x00,
                                            0x48, 0x85, 0xC0 };
    std::string entityListMask = "xxx????xxx";

    auto hits = findPattern(entityListPat, entityListMask);

    // The pointer is a RIP-relative reference. At match address M:
    // 48 8B 05 <rel32>  => pointer target = M + 7 + rel32
    for (uintptr_t m : hits) {
        int32_t rel = 0;
        if (!mem_.readRaw(m + 3, &rel, 4)) continue;
        uintptr_t target = m + 7 + rel;
        // Validate it looks like a pointer (in module range)
        if (target >= mem_.base() && target < mem_.base() + mem_.size()) {
            out.entityList = target;
            break;
        }
    }

    // View matrix pattern: 16 consecutive floats matching common
    // camera view matrix signature (e.g. 0.0 0.0 0.0 0.0 0.0 0.0 0.0 0.0
    // last row = 0 0 0 1).
    // Scan for the classic "0 0 0 1" trailing float tail preceded by
    // 3 zero rows.
    {
        std::vector<uint8_t> vmPat = {
            0,0,0,0, 0,0,0,0,
            0,0,0,0, 0,0,0,0,
            0,0,0,0, 0,0,0,0,
            0,0,0,0, 0,0,0x80,0x3F
        };
        std::string vmMask(vmPat.size(), 'x');
        auto vmHits = findPattern(vmPat, vmMask);
        if (!vmHits.empty()) {
            // View matrix usually starts 3*4 = 12 floats before the "0 0 0 1"
            out.viewMatrix = vmHits[0] - 48;
        }
    }

    out.found = (out.entityList != 0);
    return out;
}
