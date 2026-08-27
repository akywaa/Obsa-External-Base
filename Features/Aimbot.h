#pragma once
#include "../Common/Math.h"
#include <string>

struct AimbotContext {
    float bestScore = 99999.0f;
    Vector2 bestScreen = { 0, 0 };
    bool hasTarget = false;
    float screenCenterX = 0.0f;
    float screenCenterY = 0.0f;
};

bool IsNameIgnored(std::string entityName, const char* ignoreList);
void ProcessAimbotTarget(const std::string& playerName, const Vector3& headPos, const Vector3& localPos, 
                        const Matrix4& viewMatrix, int screenWidth, int screenHeight, AimbotContext& ctx);
void ApplyAimbot(const AimbotContext& ctx);