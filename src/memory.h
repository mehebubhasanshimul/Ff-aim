#pragma once
#include <windows.h>
#include <cstdint>
#include <string>
#include <vector>

class Memory {
public:
    bool attach(const std::string& processName);
    void detach();

    HANDLE handle() const { return handle_; }
    uintptr_t base() const { return base_; }
    uintptr_t size() const { return size_; }
    bool attached() const { return handle_ != nullptr; }

    template <typename T>
    T read(uintptr_t addr) const {
        T v{};
        if (!handle_) return v;
        ReadProcessMemory(handle_, (LPCVOID)addr, &v, sizeof(T), nullptr);
        return v;
    }

    bool readRaw(uintptr_t addr, void* buf, size_t size) const {
        if (!handle_) return false;
        return ReadProcessMemory(handle_, (LPCVOID)addr, buf, size, nullptr) != 0;
    }

    bool write(uintptr_t addr, const void* buf, size_t size) const {
        if (!handle_) return false;
        return WriteProcessMemory(handle_, (LPVOID)addr, buf, size, nullptr) != 0;
    }

private:
    HANDLE    handle_ = nullptr;
    uintptr_t base_   = 0;
    uintptr_t size_   = 0;
};
