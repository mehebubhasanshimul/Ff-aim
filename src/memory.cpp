#include "memory.h"
#include <tlhelp32.h>

bool Memory::attach(const std::string& processName) {
    detach();

    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return false;

    PROCESSENTRY32 pe{ sizeof(pe) };
    DWORD pid = 0;

    if (Process32First(snap, &pe)) {
        do {
            if (processName == pe.szExeFile) { pid = pe.th32ProcessID; break; }
        } while (Process32Next(snap, &pe));
    }
    CloseHandle(snap);
    if (!pid) return false;

    handle_ = OpenProcess(PROCESS_VM_READ | PROCESS_VM_WRITE | PROCESS_VM_OPERATION |
                          PROCESS_QUERY_INFORMATION, FALSE, pid);
    if (!handle_) return false;

    HANDLE modSnap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, pid);
    if (modSnap != INVALID_HANDLE_VALUE) {
        MODULEENTRY32 me{ sizeof(me) };
        if (Module32First(modSnap, &me)) {
            base_ = (uintptr_t)me.modBaseAddr;
            size_ = (uintptr_t)me.modBaseSize;
        }
        CloseHandle(modSnap);
    }
    return base_ != 0;
}

void Memory::detach() {
    if (handle_) { CloseHandle(handle_); handle_ = nullptr; }
    base_ = 0;
    size_ = 0;
}
