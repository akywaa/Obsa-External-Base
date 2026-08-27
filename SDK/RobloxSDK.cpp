#include "RobloxSDK.h"
#include "../Core/Memory.h"
#include "../Core/Offsets.h"
#include "../Common/Crypto.h"

bool IsRobloxVisible() {
    HWND robloxWindow = FindWindowW(NULL, OBF_WSTR(L"Roblox"));
    if (!robloxWindow || IsIconic(robloxWindow)) return false;
    HWND active = GetForegroundWindow();
    return (active == robloxWindow);
}

void GetChildren(uintptr_t instance, std::vector<uintptr_t>& outChildren) {
    outChildren.clear();
    if (!instance) return;

    uintptr_t childrenPtr = mem.Read<uintptr_t>(instance + offsets::Children);
    if (!childrenPtr) return;

    uintptr_t start = mem.Read<uintptr_t>(childrenPtr);
    uintptr_t end = mem.Read<uintptr_t>(childrenPtr + 0x8);

    if (start == 0 || end == 0 || start > end || (end - start) > 0x10000) return;

    size_t count = (end - start) / 16;
    if (count > 4096) return;

    std::vector<uintptr_t> buffer(count * 2);
    if (ReadProcessMemory(mem.hProcess, (LPCVOID)start, buffer.data(), count * 16, nullptr)) {
        for (size_t i = 0; i < count * 2; i += 2) {
            if (buffer[i]) outChildren.push_back(buffer[i]);
        }
    }
}

std::vector<uintptr_t> GetChildren(uintptr_t instance) {
    std::vector<uintptr_t> childrenList;
    GetChildren(instance, childrenList);
    return childrenList;
}

std::string GetInstanceName(uintptr_t instance) {
    if (!instance) return "";
    uintptr_t nameContainer = mem.Read<uintptr_t>(instance + offsets::NameContainer);
    if (!nameContainer) return "";
    return mem.ReadRobloxString(nameContainer + offsets::Name);
}

uintptr_t FindFirstChild(uintptr_t instance, const std::string& name) {
    std::vector<uintptr_t> childrenList;
    GetChildren(instance, childrenList);
    for (uintptr_t child : childrenList) {
        if (GetInstanceName(child) == name) 
            return child;
    }
    return 0;
}

uintptr_t FindFirstClass(uintptr_t instance, const std::string& className) {
    std::vector<uintptr_t> childrenList;
    GetChildren(instance, childrenList);
    for (uintptr_t child : childrenList) {
        uintptr_t classDescriptor = mem.Read<uintptr_t>(child + 0x18);
        if (classDescriptor) {
            uintptr_t classNamePtr = mem.Read<uintptr_t>(classDescriptor + 0x8);
            if (classNamePtr) {
                std::string cName = mem.ReadString(classNamePtr, 64);
                if (cName == className) return child;
            }
        }
    }
    return 0;
}