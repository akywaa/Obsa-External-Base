#pragma once
#include "../Common/Math.h"
#include <cstdint>
#include <vector>
#include <string>

void UpdateMovement(uintptr_t localPlayer, uintptr_t localChar, uintptr_t workspaceObj, uintptr_t playersService, Vector3& localPos, const std::vector<std::string>& playerNames);