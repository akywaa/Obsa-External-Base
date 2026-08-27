#include "World.h"
#include "../Common/Config.h"
#include "../Common/Math.h"
#include "../Core/Memory.h"
#include "../Core/Offsets.h"
#include "../SDK/RobloxSDK.h"
#include <chrono>
#include <thread>

void AspectRatioThread() {
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_NORMAL);

    uintptr_t cachedCamera = 0;
    DWORD lastUpdate = 0;
    bool wasEnabled = false;

    while (true) {
        if (!mem.IsAttached() || mem.BaseAddress == 0) {
            cachedCamera = 0;
            Sleep(200);
            continue;
        }

        if (GetTickCount() - lastUpdate > 1500 || cachedCamera == 0) {
            uintptr_t fakeDataModel = mem.Read<uintptr_t>(mem.BaseAddress + offsets::FakeDataModelPointer);
            if (fakeDataModel) {
                uintptr_t dataModel = mem.Read<uintptr_t>(fakeDataModel + offsets::RealDataModel);
                if (dataModel) {
                    uintptr_t workspace = mem.Read<uintptr_t>(dataModel + offsets::Workspace);
                    if (!workspace) workspace = FindFirstClass(dataModel, "Workspace");

                    if (workspace) {
                        cachedCamera = mem.Read<uintptr_t>(workspace + offsets::CurrentCamera);
                    }
                }
            }
            lastUpdate = GetTickCount();
        }

        if (cfg::aspect_ratio_enabled && cachedCamera) {
            wasEnabled = true;
            Matrix3x3 rot = mem.Read<Matrix3x3>(cachedCamera + offsets::CameraRotation);

            float right_len_sq = rot.r00 * rot.r00 + rot.r10 * rot.r10 + rot.r20 * rot.r20;

            if (right_len_sq > 0.90f && right_len_sq < 1.10f) {
                float aspectVal = cfg::aspect_ratio_value;
                if (aspectVal <= 0.05f) aspectVal = 0.05f;

                float scale = 1.0f / aspectVal;
                rot.r00 *= scale;
                rot.r10 *= scale;
                rot.r20 *= scale;

                mem.Write<Matrix3x3>(cachedCamera + offsets::CameraRotation, rot);
            }
        }
        else if (wasEnabled && cachedCamera) {
            wasEnabled = false;
        }

        Sleep(5);
    }
}

void UpdateLighting(uintptr_t lightingObj) {
    if (!lightingObj) return;

    static bool wasLightingModified = false;
    static uintptr_t lastLightingObj = 0;
    static float origBrightness = 1.0f;
    static float origClockTime = 14.0f;
    static float origFogEnd = 100000.0f;
    static bool origShadows = true;
    static Color3 origAmbient = { 0.5f, 0.5f, 0.5f };
    static Color3 origOutdoorAmbient = { 0.5f, 0.5f, 0.5f };
    static Color3 origColorShiftTop = { 0.0f, 0.0f, 0.0f };
    static Color3 origColorShiftBot = { 0.0f, 0.0f, 0.0f };
    static float origDiffuse = 0.0f;
    static float origSpecular = 0.0f;

    if (lightingObj != lastLightingObj) {
        wasLightingModified = false;
        lastLightingObj = lightingObj;
    }

    if (cfg::fullbright_enabled.load() || cfg::custom_ambient_enabled.load()) {
        if (!wasLightingModified) {
            origBrightness = mem.Read<float>(lightingObj + offsets::Lighting_Brightness);
            origClockTime = mem.Read<float>(lightingObj + offsets::Lighting_ClockTime);
            origFogEnd = mem.Read<float>(lightingObj + offsets::Lighting_FogEnd);
            origShadows = mem.Read<bool>(lightingObj + offsets::Lighting_GlobalShadows);
            origAmbient = mem.Read<Color3>(lightingObj + offsets::Lighting_Ambient);
            origOutdoorAmbient = mem.Read<Color3>(lightingObj + offsets::Lighting_OutdoorAmbient);
            origColorShiftTop = mem.Read<Color3>(lightingObj + offsets::Lighting_ColorShift_Top);
            origColorShiftBot = mem.Read<Color3>(lightingObj + offsets::Lighting_ColorShift_Bottom);
            origDiffuse = mem.Read<float>(lightingObj + offsets::Lighting_EnvironmentDiffuseScale);
            origSpecular = mem.Read<float>(lightingObj + offsets::Lighting_EnvironmentSpecularScale);
            wasLightingModified = true;
        }

        mem.Write<float>(lightingObj + offsets::Lighting_Brightness, 3.0f);
        mem.Write<float>(lightingObj + offsets::Lighting_FogEnd, 1000000.0f);
        mem.Write<bool>(lightingObj + offsets::Lighting_GlobalShadows, false);

        Color3 targetColor = cfg::custom_ambient_enabled.load() ?
            Color3{ cfg::custom_ambient_color[0], cfg::custom_ambient_color[1], cfg::custom_ambient_color[2] } :
            Color3{ 1.0f, 1.0f, 1.0f };

        mem.Write<Color3>(lightingObj + offsets::Lighting_Ambient, targetColor);
        mem.Write<Color3>(lightingObj + offsets::Lighting_OutdoorAmbient, targetColor);
        mem.Write<Color3>(lightingObj + offsets::Lighting_ColorShift_Top, targetColor);
        mem.Write<Color3>(lightingObj + offsets::Lighting_ColorShift_Bottom, targetColor);

        static auto lastLightingUpdate = std::chrono::steady_clock::now();
        static float fakeTime = 14.0f;
        static float diffuseWobble = 0.0f;

        auto now = std::chrono::steady_clock::now();
        if (std::chrono::duration_cast<std::chrono::milliseconds>(now - lastLightingUpdate).count() > 250) {
            fakeTime = (fakeTime == 14.0f) ? 14.1f : 14.0f;
            diffuseWobble = (diffuseWobble == 0.0f) ? 0.01f : 0.0f;
            lastLightingUpdate = now;
        }

        mem.Write<float>(lightingObj + offsets::Lighting_ClockTime, fakeTime);
        mem.Write<float>(lightingObj + offsets::Lighting_EnvironmentDiffuseScale, diffuseWobble);
        mem.Write<float>(lightingObj + offsets::Lighting_EnvironmentSpecularScale, 0.0f);
    }
    else if (wasLightingModified) {
        mem.Write<float>(lightingObj + offsets::Lighting_Brightness, origBrightness);
        mem.Write<float>(lightingObj + offsets::Lighting_ClockTime, origClockTime);
        mem.Write<float>(lightingObj + offsets::Lighting_FogEnd, origFogEnd);
        mem.Write<bool>(lightingObj + offsets::Lighting_GlobalShadows, origShadows);
        mem.Write<Color3>(lightingObj + offsets::Lighting_Ambient, origAmbient);
        mem.Write<Color3>(lightingObj + offsets::Lighting_OutdoorAmbient, origOutdoorAmbient);
        mem.Write<Color3>(lightingObj + offsets::Lighting_ColorShift_Top, origColorShiftTop);
        mem.Write<Color3>(lightingObj + offsets::Lighting_ColorShift_Bottom, origColorShiftBot);
        mem.Write<float>(lightingObj + offsets::Lighting_EnvironmentDiffuseScale, origDiffuse);
        mem.Write<float>(lightingObj + offsets::Lighting_EnvironmentSpecularScale, origSpecular);
        wasLightingModified = false;
    }
}
