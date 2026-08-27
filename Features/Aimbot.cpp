#include "Aimbot.h"
#include "../Common/Config.h"
#include <algorithm>
#include <sstream>
#include <random>

bool IsNameIgnored(std::string entityName, const char* ignoreList) {
    if (strlen(ignoreList) == 0) return false;

    std::transform(entityName.begin(), entityName.end(), entityName.begin(), ::tolower);

    std::string listStr = ignoreList;
    std::stringstream ss(listStr);
    std::string token;

    while (std::getline(ss, token, ',')) {
        token.erase(0, token.find_first_not_of(" \t\r\n"));
        token.erase(token.find_last_not_of(" \t\r\n") + 1);
        if (token.empty()) continue;

        std::transform(token.begin(), token.end(), token.begin(), ::tolower);

        if (entityName.find(token) != std::string::npos) {
            return true;
        }
    }
    return false;
}

void ProcessAimbotTarget(const std::string& playerName, const Vector3& headPos, const Vector3& localPos, 
                        const Matrix4& viewMatrix, int screenWidth, int screenHeight, AimbotContext& ctx) {
    if (!cfg::aim_enabled || IsNameIgnored(playerName, cfg::aim_ignore_names)) return;

    Vector2 screenHead;
    float headDepth;
    if (WorldToScreen(headPos, screenHead, headDepth, viewMatrix, screenWidth, screenHeight)) {
        float dx = screenHead.x - ctx.screenCenterX;
        float dy = screenHead.y - ctx.screenCenterY;
        float distToCenter = sqrtf(dx * dx + dy * dy);
        if (distToCenter < cfg::aim_fov) {
            float dist3D = localPos.Dist(headPos);
            float targetScore = distToCenter + (dist3D * 1.5f);
            if (targetScore < ctx.bestScore) {
                ctx.bestScore = targetScore;
                static std::mt19937 rng(std::random_device{}());
                std::uniform_real_distribution<float> dist(-2.0f, 2.0f);
                float noiseX = dist(rng);
                float noiseY = dist(rng);
                ctx.bestScreen.x = screenHead.x + noiseX;
                ctx.bestScreen.y = screenHead.y + noiseY;
                ctx.hasTarget = true;
            }
        }
    }
}

void ApplyAimbot(const AimbotContext& ctx) {
    if (!cfg::aim_enabled || !ctx.hasTarget || !(GetAsyncKeyState(cfg::aim_key) & 0x8000)) return;

    float deltaX = ctx.bestScreen.x - ctx.screenCenterX;
    float deltaY = ctx.bestScreen.y - ctx.screenCenterY;
    deltaX = (deltaX * cfg::aim_sens) / cfg::aim_smooth;
    deltaY = (deltaY * cfg::aim_sens) / cfg::aim_smooth;

    float deadzone = (cfg::aim_smooth <= 3.0f) ? 2.0f : 1.0f;
    if (abs(deltaX) > deadzone || abs(deltaY) > deadzone) {
        INPUT input = {};
        input.type = INPUT_MOUSE;
        input.mi.dx = (LONG)deltaX;
        input.mi.dy = (LONG)deltaY;
        input.mi.mouseData = 0;
        input.mi.dwFlags = MOUSEEVENTF_MOVE;
        SendInput(1, &input, sizeof(INPUT));
    }
}