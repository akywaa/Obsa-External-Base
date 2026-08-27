#pragma once
#include "../Common/Math.h"
#include "../Common/GameState.h"
#include "imgui.h"
#include <string>
#include <vector>

void DrawCenteredText(ImDrawList* drawList, ImVec2 pos, ImColor color, const char* text);
void RenderRadar(ImDrawList*& radarDrawList, ImVec2& radarCenter, float& radarRadius, bool menuOpen, bool robloxVisible);
void RenderRadarViewCone(ImDrawList* radarDrawList, const ImVec2& radarCenter, float radarRadius, const Matrix4& viewMatrix);
void RenderRadarEntity(ImDrawList* radarDrawList, const ImVec2& radarCenter, float radarRadius, const Vector3& rootPos, const Vector3& localPos, const std::string& playerName);
void RenderEntityESP(ImDrawList* drawList, const PlayerEntity& entity, const Vector3& localPos, const Matrix4& viewMatrix, int screenWidth, int screenHeight);