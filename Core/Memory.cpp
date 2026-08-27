#include "Memory.h"
#include "Offsets.h"
#include "../Common/Crypto.h"

Memory mem;

bool Memory::Attach(const wchar_t* ProcessName) {
    PROCESSENTRY32W entry = { sizeof(PROCESSENTRY32W) };
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);

    if (Process32FirstW(snapshot, &entry)) {
        do {
            if (!_wcsicmp(entry.szExeFile, ProcessName)) {
                hProcess = OpenProcess(PROCESS_VM_READ | PROCESS_VM_WRITE | PROCESS_VM_OPERATION, FALSE, entry.th32ProcessID);
                CloseHandle(snapshot);

                if (hProcess) {
                    BaseAddress = GetModuleBase(entry.th32ProcessID, ProcessName);
                    std::cout << "[+] Attached to Roblox successfully!" << std::endl;

                    HMODULE ntdll = GetModuleHandleW(OBF_WSTR(L"ntdll.dll"));
                    if (!ntdll) ntdll = LoadLibraryW(OBF_WSTR(L"ntdll.dll"));
                    if (ntdll) {
                        pNtRead = (NtReadVirtualMemory_t)GetProcAddress(ntdll, OBF_STR("NtReadVirtualMemory"));
                        pNtWrite = (NtWriteVirtualMemory_t)GetProcAddress(ntdll, OBF_STR("NtWriteVirtualMemory"));
                    }
                    return true;
                }
                return false;
            }
        } while (Process32NextW(snapshot, &entry));
    }
    CloseHandle(snapshot);
    return false;
}

void Memory::Detach() {
    if (hProcess) { CloseHandle(hProcess); hProcess = NULL; }
    BaseAddress = 0;
    pNtRead = nullptr;
    pNtWrite = nullptr;
}

bool Memory::IsAttached() {
    if (!hProcess) return false;
    DWORD exitCode = 0;
    if (GetExitCodeProcess(hProcess, &exitCode)) return (exitCode == STILL_ACTIVE);
    return false;
}

uintptr_t Memory::GetModuleBase(DWORD pid, const wchar_t* modName) {
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE | TH32CS_SNAPMODULE32, pid);
    if (snap == INVALID_HANDLE_VALUE) return 0;
    MODULEENTRY32W mod = { sizeof(MODULEENTRY32W) };
    if (Module32FirstW(snap, &mod)) {
        do {
            if (!_wcsicmp(mod.szModule, modName)) {
                CloseHandle(snap);
                return (uintptr_t)mod.modBaseAddr;
            }
        } while (Module32NextW(snap, &mod));
    }
    CloseHandle(snap);
    return 0;
}

std::string Memory::ReadString(uintptr_t address, int length) {
    if (!hProcess || address == 0 || length <= 0 || length > 128) return "";
    std::vector<char> buffer(length + 1, 0);
    ReadProcessMemory(hProcess, (LPCVOID)address, buffer.data(), length, nullptr);
    return std::string(buffer.data());
}

std::string Memory::ReadRobloxString(uintptr_t address) {
    if (!hProcess || address < 0x1000) return "";
    size_t length = Read<size_t>(address + offsets::StringLength);
    if (length > 200) length = 0;
    if (length >= 16) {
        uintptr_t ptr = Read<uintptr_t>(address);
        if (!ptr) return "";
        return ReadString(ptr, (int)length);
    }
    else {
        return ReadString(address, (int)length > 0 ? (int)length : 15);
    }
}