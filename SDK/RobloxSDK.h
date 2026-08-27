#pragma once
#include <cstdint>
#include <vector>
#include <string>
#include <Windows.h>

void GetChildren(uintptr_t instance, std::vector<uintptr_t>& outChildren);
std::vector<uintptr_t> GetChildren(uintptr_t instance);
std::string GetInstanceName(uintptr_t instance);
uintptr_t FindFirstChild(uintptr_t instance, const std::string& name);
uintptr_t FindFirstClass(uintptr_t instance, const std::string& className);
bool IsRobloxVisible();