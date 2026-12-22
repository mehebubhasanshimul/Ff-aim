#pragma once
#include "memory.h"
#include <vector>
#include <string>

struct FoundOffsets {
    uintptr_t entityList   = 0;
    uintptr_t entityCount  = 0;
    uintptr_t viewMatrix   = 0;
    uintptr_t localPlayer  = 0;
    bool      found        = false;
};

class Scanner {
public:
    Scanner(Memory& mem) : mem_(mem) {}

    // Scan the emulator process module for known patterns.
    // Returns whatever it manages to locate; found=true if at least
    // entityList + viewMatrix were located.
    FoundOffsets scan();

    // Find all matches of a byte pattern within the module range.
    std::vector<uintptr_t> findPattern(const std::vector<uint8_t>& pattern,
                                       const std::string& mask);

private:
    Memory& mem_;
};
