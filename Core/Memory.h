#pragma once
#include <Windows.h>
#include <TlHelp32.h>
#include <string>
#include <vector>
#include <iostream>

class Memory {
public:
    HANDLE hProcess = NULL;
    uintptr_t BaseAddress = 0;

    typedef LONG(WINAPI* NtReadVirtualMemory_t)(HANDLE, PVOID, PVOID, SIZE_T, PSIZE_T);
    typedef LONG(WINAPI* NtWriteVirtualMemory_t)(HANDLE, PVOID, PVOID, SIZE_T, PSIZE_T);
    NtReadVirtualMemory_t pNtRead = nullptr;
    NtWriteVirtualMemory_t pNtWrite = nullptr;

    bool Attach(const wchar_t* ProcessName);
    void Detach();
    bool IsAttached();
    uintptr_t GetModuleBase(DWORD pid, const wchar_t* modName);

    template <typename T>
    T Read(uintptr_t address) {
        T buffer{};
        if (!hProcess || address == 0) return buffer;
        if (pNtRead) {
            SIZE_T bytesRead = 0;
            LONG status = pNtRead(hProcess, (PVOID)address, &buffer, sizeof(T), &bytesRead);
            if (status == 0 && bytesRead == sizeof(T)) return buffer;
        }
        ReadProcessMemory(hProcess, (LPCVOID)address, &buffer, sizeof(T), nullptr);
        return buffer;
    }

    template <typename T>
    bool Write(uintptr_t address, T value) {
        if (!hProcess || address == 0) return false;
        if (pNtWrite) {
            SIZE_T bytesWritten = 0;
            LONG status = pNtWrite(hProcess, (PVOID)address, &value, sizeof(T), &bytesWritten);
            if (status == 0 && bytesWritten == sizeof(T)) return true;
        }
        SIZE_T bytesWritten = 0;
        return WriteProcessMemory(hProcess, (LPVOID)address, &value, sizeof(T), &bytesWritten) && bytesWritten == sizeof(T);
    }

    template <typename T>
    bool ReadArray(uintptr_t address, T* buffer, size_t count) {
        if (!hProcess || address == 0 || !buffer) return false;
        SIZE_T bytesRead = 0;
        return ReadProcessMemory(hProcess, (LPCVOID)address, buffer, sizeof(T) * count, &bytesRead) && bytesRead == sizeof(T) * count;
    }

    std::string ReadString(uintptr_t address, int length);
    std::string ReadRobloxString(uintptr_t address);
};

extern Memory mem;