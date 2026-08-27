#include "Visuals.h"
#include "../Common/Config.h"
#include "../Core/Memory.h"
#include "../Core/Offsets.h"
#include "../SDK/RobloxSDK.h"
#include <unordered_map>
#include <cmath>

void DrawCenteredText(ImDrawList* drawList, ImVec2 pos, ImColor color, const char* text) {
    ImVec2 textSize = ImGui::CalcTextSize(text);
    drawList->AddText(ImVec2(pos.x - (textSize.x / 2.0f), pos.y), color, text);
}

void RenderRadar(ImDrawList*& radarDrawList, ImVec2& radarCenter, float& radarRadius, bool menuOpen, bool robloxVisible) {
    if (!cfg::radar_enabled || !robloxVisible) return;

    ImGuiWindowFlags radarFlags = ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize;
    if (!menuOpen) radarFlags |= ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoInputs;

    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0, 0, 0, 0));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);

    ImGui::SetNextWindowSize(ImVec2(250, 250), ImGuiCond_FirstUseEver);
    static bool radarOpen = true;
    bool radarEnabled = cfg::radar_enabled.load();
    ImGui::Begin("Radar", &radarOpen, radarFlags);
    if (!radarOpen) {
        cfg::radar_enabled.store(false);
        radarOpen = true;
    }

    radarDrawList = ImGui::GetWindowDrawList();
    ImVec2 radarPos = ImGui::GetWindowPos();
    ImVec2 radarSize = ImGui::GetWindowSize();

    float titleBarHeight = menuOpen ? 20.0f : 0.0f;
    radarCenter = ImVec2(radarPos.x + radarSize.x / 2.0f, radarPos.y + radarSize.y / 2.0f + titleBarHeight / 2.0f);
    radarRadius = (radarSize.x < radarSize.y ? radarSize.x : radarSize.y) / 2.0f - 15.0f;

    radarDrawList->AddCircleFilled(radarCenter, radarRadius, ImColor(15, 15, 15, 230));
    radarDrawList->AddCircle(radarCenter, radarRadius, ImColor(100, 100, 100, 255), 0, 2.0f);
    radarDrawList->AddLine(ImVec2(radarCenter.x, radarCenter.y - radarRadius), ImVec2(radarCenter.x, radarCenter.y + radarRadius), ImColor(80, 80, 80, 150));
    radarDrawList->AddLine(ImVec2(radarCenter.x - radarRadius, radarCenter.y), ImVec2(radarCenter.x + radarRadius, radarCenter.y), ImColor(80, 80, 80, 150));
    radarDrawList->AddCircleFilled(radarCenter, 4.0f, ImColor(255, 255, 255));
    radarDrawList->AddCircle(radarCenter, 4.0f, ImColor(0, 0, 0), 0, 1.0f);

    ImGui::End();
    ImGui::PopStyleVar();
    ImGui::PopStyleColor();
}

void RenderRadarViewCone(ImDrawList* radarDrawList, const ImVec2& radarCenter, float radarRadius, const Matrix4& viewMatrix) {
    if (!cfg::radar_enabled || !radarDrawList) return;

    float lookX = viewMatrix.data[12];
    float lookZ = viewMatrix.data[14];
    float mag = sqrtf(lookX * lookX + lookZ * lookZ);
    if (mag > 0.001f) {
        lookX /= mag;
        lookZ /= mag;
        float rayLength = radarRadius - 2.0f;
        float fov = 3.14159f / 5.0f;
        float leftX = lookX * cosf(-fov) - lookZ * sinf(-fov);
        float leftZ = lookX * sinf(-fov) + lookZ * cosf(-fov);
        float rightX = lookX * cosf(fov) - lookZ * sinf(fov);
        float rightZ = lookX * sinf(fov) + lookZ * cosf(fov);
        ImVec2 p1 = radarCenter;
        ImVec2 p2 = ImVec2(radarCenter.x + leftX * rayLength, radarCenter.y + leftZ * rayLength);
        ImVec2 p3 = ImVec2(radarCenter.x + rightX * rayLength, radarCenter.y + rightZ * rayLength);
        radarDrawList->AddTriangleFilled(p1, p2, p3, ImColor(255, 255, 255, 30));
        radarDrawList->AddLine(p1, ImVec2(radarCenter.x + lookX * rayLength, radarCenter.y + lookZ * rayLength), ImColor(255, 255, 255, 100), 1.0f);
        radarDrawList->AddLine(p1, p2, ImColor(255, 255, 255, 60), 1.0f);
        radarDrawList->AddLine(p1, p3, ImColor(255, 255, 255, 60), 1.0f);
    }
}

void RenderRadarEntity(ImDrawList* radarDrawList, const ImVec2& radarCenter, float radarRadius, const Vector3& rootPos, const Vector3& localPos, const std::string& playerName) {
    if (!cfg::radar_enabled || !radarDrawList) return;

    float dx = rootPos.x - localPos.x;
    float dz = rootPos.z - localPos.z;
    float scale = radarRadius / cfg::radar_range;
    float radarX = dx * scale;
    float radarY = dz * scale;
    float distToCenter = sqrtf(radarX * radarX + radarY * radarY);
    if (distToCenter < radarRadius) {
        ImVec2 dotPos = ImVec2(radarCenter.x + radarX, radarCenter.y + radarY);
        ImColor rColor = ImColor(cfg::esp_color[0], cfg::esp_color[1], cfg::esp_color[2]);
        radarDrawList->AddCircleFilled(dotPos, 4.0f, rColor);
        radarDrawList->AddCircle(dotPos, 4.0f, ImColor(0, 0, 0), 0, 1.0f);
        if (cfg::esp_names)
            radarDrawList->AddText(ImVec2(dotPos.x + 6.0f, dotPos.y - 6.0f), ImColor(255, 255, 255), playerName.c_str());
    }
}

void RenderEntityESP(ImDrawList* drawList, const PlayerEntity& entity, const Vector3& localPos, const Matrix4& viewMatrix, int screenWidth, int screenHeight) {
    if (entity.health <= 0.0f) return;

    Vector3 rootPos = entity.rootPos;
    float health = entity.health;
    float maxHealth = entity.maxHealth > 0.0f ? entity.maxHealth : 100.0f;

    Vector3 topPos = rootPos;
    topPos.y += 2.5f;

    Vector3 bottomPos = rootPos;
    bottomPos.y -= 3.0f;

    Vector2 screenPos, screenTop, screenBottom;
    float depth, d1, d2;

    if (!WorldToScreen(rootPos, screenPos, depth, viewMatrix, screenWidth, screenHeight)) return;
    if (!WorldToScreen(topPos, screenTop, d1, viewMatrix, screenWidth, screenHeight)) return;
    if (!WorldToScreen(bottomPos, screenBottom, d2, viewMatrix, screenWidth, screenHeight)) return;

    float distance = localPos.Dist(rootPos);
    float boxHeight = std::abs(screenBottom.y - screenTop.y);
    float boxWidth = boxHeight * 0.55f;

    ImVec2 topLeft = ImVec2(screenPos.x - (boxWidth / 2.0f), screenTop.y);
    ImVec2 bottomRight = ImVec2(screenPos.x + (boxWidth / 2.0f), screenBottom.y);

    if (cfg::esp_head && entity.hasHead) {
        Vector2 screenRealHead; float headDepth;
        if (WorldToScreen(entity.headPos, screenRealHead, headDepth, viewMatrix, screenWidth, screenHeight)) {
            float radius = boxHeight / 15.0f;
            if (radius < 2.5f) radius = 2.5f;
            if (radius > 15.0f) radius = 15.0f;
            ImColor hColor = ImColor(cfg::esp_head_color[0], cfg::esp_head_color[1], cfg::esp_head_color[2]);
            drawList->AddCircleFilled(ImVec2(screenRealHead.x, screenRealHead.y), radius, hColor);
            drawList->AddCircle(ImVec2(screenRealHead.x, screenRealHead.y), radius, ImColor(0, 0, 0, 150), 0, 1.0f);
        }
    }

    ImColor espColor = ImColor(cfg::esp_color[0], cfg::esp_color[1], cfg::esp_color[2]);

    if (cfg::esp_lines)
        drawList->AddLine(ImVec2(screenWidth / 2.0f, screenHeight / 2.0f), ImVec2(screenPos.x, screenPos.y), espColor, 1.0f);

    if (cfg::esp_boxes) {
        drawList->AddRect(topLeft, bottomRight, espColor, 0, 0, 1.5f);
        drawList->AddRect(ImVec2(topLeft.x - 1, topLeft.y - 1), ImVec2(bottomRight.x + 1, bottomRight.y + 1), ImColor(0, 0, 0, 150), 0, 0, 1.0f);
    }

    if (cfg::esp_health && maxHealth > 0) {
        float healthPerc = health / maxHealth;
        if (healthPerc > 1.0f) healthPerc = 1.0f;
        if (healthPerc < 0.0f) healthPerc = 0.0f;
        ImColor healthColor = ImColor(255 - (int)(healthPerc * 255), (int)(healthPerc * 255), 0);
        float barH = boxHeight * healthPerc;
        drawList->AddRectFilled(ImVec2(topLeft.x - 6, topLeft.y), ImVec2(topLeft.x - 3, bottomRight.y), ImColor(0, 0, 0, 180));
        drawList->AddRectFilled(ImVec2(topLeft.x - 5, bottomRight.y - barH), ImVec2(topLeft.x - 4, bottomRight.y), healthColor);
    }

    float textX = topLeft.x + (boxWidth / 2.0f);
    float textY = topLeft.y - 18.0f;

    if (cfg::esp_names) {
        DrawCenteredText(drawList, ImVec2(textX + 1, textY + 1), ImColor(0, 0, 0), entity.name.c_str());
        DrawCenteredText(drawList, ImVec2(textX, textY), ImColor(255, 255, 255), entity.name.c_str());
        textY -= 15.0f;
    }

    if (cfg::esp_distance) {
        std::string distText = "[" + std::to_string((int)distance) + " m]";
        DrawCenteredText(drawList, ImVec2(textX + 1, textY + 1), ImColor(0, 0, 0), distText.c_str());
        DrawCenteredText(drawList, ImVec2(textX, textY), ImColor(200, 200, 200), distText.c_str());
    }
}