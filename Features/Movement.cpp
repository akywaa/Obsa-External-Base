#include "Movement.h"
#include "../Common/Config.h"
#include "../Core/Memory.h"
#include "../Core/Offsets.h"
#include "../SDK/RobloxSDK.h"
#include <algorithm>

void UpdateMovement(uintptr_t localPlayer, uintptr_t localChar, uintptr_t workspaceObj, uintptr_t playersService, Vector3& localPos, const std::vector<std::string>& playerNames) {
    if (!localChar) return;

    uintptr_t localRoot = FindFirstChild(localChar, "HumanoidRootPart");
    if (!localRoot) return;

    uintptr_t localPrim = mem.Read<uintptr_t>(localRoot + offsets::Primitive);
    if (!localPrim) return;

    localPos = mem.Read<Vector3>(localPrim + offsets::Position);

    static int tpFrames = 0;
    static Vector3 tpTargetPos;

    // Airstuck
    static Vector3 stuckPos;
    static bool isStuck = false;

    if (cfg::airstuck_enabled && (GetAsyncKeyState(VK_MENU) & 0x8000)) {
        if (!isStuck) { stuckPos = localPos; isStuck = true; }
        mem.Write<Vector3>(localPrim + offsets::Position, stuckPos);
        mem.Write<Vector3>(localPrim + offsets::AssemblyLinearVelocity, { 0.0f, 0.0f, 0.0f });
    }
    else {
        isStuck = false;
    }

    // Infinite jump
    static bool wasSpacePressed = false;
    bool isSpacePressed = (GetAsyncKeyState(VK_SPACE) & 0x8000);
    if (cfg::infjump_enabled && isSpacePressed && !wasSpacePressed && !isStuck) {
        Vector3 vel = mem.Read<Vector3>(localPrim + offsets::AssemblyLinearVelocity);
        vel.y = 50.0f;
        mem.Write<Vector3>(localPrim + offsets::AssemblyLinearVelocity, vel);
    }
    wasSpacePressed = isSpacePressed;

    // Teleport to player
    if (cfg::execute_player_tp) {
        cfg::execute_player_tp = false;
        if (!playerNames.empty() && cfg::selected_player_idx < (int)playerNames.size()) {
            std::string targetName = playerNames[cfg::selected_player_idx];
            std::transform(targetName.begin(), targetName.end(), targetName.begin(), ::tolower);
            std::vector<uintptr_t> mvChildren;
        GetChildren(playersService, mvChildren);
        for (uintptr_t player : mvChildren) {
                if (player == localPlayer) continue;
                std::string pName = GetInstanceName(player);
                std::string pNameLower = pName;
                std::transform(pNameLower.begin(), pNameLower.end(), pNameLower.begin(), ::tolower);
                if (pNameLower == targetName) {
                    uintptr_t character = mem.Read<uintptr_t>(player + offsets::ModelInstance);
                    if (!character && workspaceObj) {
                        character = FindFirstChild(workspaceObj, pName);
                    }
                    if (character) {
                        uintptr_t targetRoot = FindFirstChild(character, "HumanoidRootPart");
                        if (!targetRoot) targetRoot = FindFirstChild(character, "Head");
                        if (targetRoot) {
                            uintptr_t targetPrim = mem.Read<uintptr_t>(targetRoot + offsets::Primitive);
                            if (targetPrim) {
                                Vector3 tPos = mem.Read<Vector3>(targetPrim + offsets::Position);
                                tpTargetPos = tPos;
                                tpTargetPos.x += 3.0f;
                                tpTargetPos.y += 3.5f;
                                tpFrames = 80;
                                break;
                            }
                        }
                    }
                }
            }
        }
    }

    if (tpFrames > 0 && !isStuck) {
        mem.Write<Vector3>(localPrim + offsets::Position, tpTargetPos);
        mem.Write<Vector3>(localPrim + offsets::AssemblyLinearVelocity, { 0.0f, 0.0f, 0.0f });
        tpFrames--;
    }

    // Walkspeed
    static bool wasWalkspeedModified = false;
    uintptr_t localHumanoid = FindFirstChild(localChar, "Humanoid");

    if (localHumanoid) {
        if (cfg::walkspeed_enabled) {
            mem.Write<float>(localHumanoid + offsets::Walkspeed, cfg::walkspeed_value);
            mem.Write<float>(localHumanoid + offsets::WalkspeedCheck, cfg::walkspeed_value);
            wasWalkspeedModified = true;
        }
        else if (wasWalkspeedModified) {
            mem.Write<float>(localHumanoid + offsets::Walkspeed, 16.0f);
            mem.Write<float>(localHumanoid + offsets::WalkspeedCheck, 16.0f);
            wasWalkspeedModified = false;
        }
    }

    // Noclip
    static bool wasNoclip = false;
    if (cfg::noclip_enabled) {
        std::vector<uintptr_t> ncChildren;
        GetChildren(localChar, ncChildren);
        for (uintptr_t child : ncChildren) {
            std::string partName = GetInstanceName(child);

            if (partName == "HumanoidRootPart" || partName == "Torso" || partName == "UpperTorso" || partName == "LowerTorso" || partName == "Head" ||
                partName.find("Arm")    != std::string::npos ||
                partName.find("Leg")    != std::string::npos ||
                partName.find("Hand")   != std::string::npos ||
                partName.find("Foot")   != std::string::npos ||
                partName.find("Hitbox") != std::string::npos) {
                uintptr_t prim = mem.Read<uintptr_t>(child + offsets::Primitive);
                if (prim) {
                    uint32_t flags = mem.Read<uint32_t>(prim + offsets::PrimFlags);
                    if (flags & 0x8) mem.Write<uint32_t>(prim + offsets::PrimFlags, flags & ~0x8);
                }
            }

            uintptr_t handle = FindFirstChild(child, "Handle");
            if (handle) {
                uintptr_t prim = mem.Read<uintptr_t>(handle + offsets::Primitive);
                if (prim) {
                    uint32_t flags = mem.Read<uint32_t>(prim + offsets::PrimFlags);
                    if (flags & 0x8) mem.Write<uint32_t>(prim + offsets::PrimFlags, flags & ~0x8);
                }
            }
        }
        wasNoclip = true;
    }
    else {
        if (wasNoclip) {
            std::vector<uintptr_t> ncChildren;
            GetChildren(localChar, ncChildren);
            for (uintptr_t child : ncChildren) {
                std::string partName = GetInstanceName(child);

                if (partName == "HumanoidRootPart" || partName == "Torso" || partName == "UpperTorso" || partName == "LowerTorso" || partName == "Head") {
                    uintptr_t prim = mem.Read<uintptr_t>(child + offsets::Primitive);
                    if (prim) {
                        uint32_t flags = mem.Read<uint32_t>(prim + offsets::PrimFlags);
                        if ((flags & 0x8) == 0) mem.Write<uint32_t>(prim + offsets::PrimFlags, flags | 0x8);
                    }
                }
            }
            wasNoclip = false;
        }
    }
}