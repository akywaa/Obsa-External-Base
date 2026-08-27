#pragma once
#include <cstdint>

namespace offsets {
    inline uintptr_t FakeDataModelPointer = 0x8c45bf8;
    inline uintptr_t RealDataModel = 0x1d8;
    inline uintptr_t GameLoaded = 0x5c0;

    inline uintptr_t VisualEnginePointer = 0x8282058;
    inline uintptr_t ViewMatrix = 0x180;

    inline uintptr_t Children = 0x78;
    inline uintptr_t NameContainer = 0x70;
    inline uintptr_t Name = 0x8;
    inline uintptr_t StringLength = 0x10;

    inline uintptr_t LocalPlayer = 0x130;
    inline uintptr_t ModelInstance = 0x298;

    inline uintptr_t Health = 0x190;
    inline uintptr_t MaxHealth = 0x1a8;
    inline uintptr_t Walkspeed = 0x1d0;
    inline uintptr_t WalkspeedCheck = 0x3bc;
    inline uintptr_t MoveDirection = 0x140;
    inline uintptr_t PlatformStand = 0x1dc;

    inline uintptr_t Primitive = 0x188;
    inline uintptr_t Position = 0xec;
    inline uintptr_t ValueBaseValue = 0x50;

    inline uintptr_t PrimFlags = 0x1b6;
    inline uintptr_t AssemblyLinearVelocity = 0xf8;

    inline uintptr_t Workspace = 0x158;
    inline uintptr_t CurrentCamera = 0x498;
    inline uintptr_t CameraRotation = 0xd8;
    inline uintptr_t FieldOfView = 0x140;

    inline uintptr_t Lighting_Brightness = 0x120;
    inline uintptr_t Lighting_ClockTime = 0x1b8;
    inline uintptr_t Lighting_FogEnd = 0x134;
    inline uintptr_t Lighting_GlobalShadows = 0x148;
    inline uintptr_t Lighting_Ambient = 0xd8;
    inline uintptr_t Lighting_OutdoorAmbient = 0x108;
    inline uintptr_t Lighting_ColorShift_Top = 0xe4;
    inline uintptr_t Lighting_ColorShift_Bottom = 0xf0;
    inline uintptr_t Lighting_EnvironmentDiffuseScale = 0x124;
    inline uintptr_t Lighting_EnvironmentSpecularScale = 0x128;
}