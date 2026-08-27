#pragma once
#include "imgui.h"
#include "imgui_internal.h"
#include <Windows.h>
#include "../Common/FontAwesomeBytes.h"
#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <functional>
#include <cmath>
#include <algorithm>
#include <cfloat>
#include <atomic>

#ifndef ICON_FA_CHEVRON_RIGHT
#define ICON_FA_CHEVRON_RIGHT "\xef\x81\x94"
#define ICON_FA_CHEVRON_DOWN  "\xef\x81\xb8"
#define ICON_FA_KEYBOARD      "\xef\x84\x9c"
#define ICON_FA_HAND          "\xef\x89\x96"
#define ICON_FA_TRASH         "\xef\x87\xb8"
#define ICON_FA_CHECK         "\xef\x80\x8c"
#define ICON_FA_TRIANGLE_EXCLAMATION "\xef\x81\xb1"
#define ICON_FA_CIRCLE        "\xef\x84\x91"
#define ICON_FA_PLUS          "\xef\x81\xa7"
#define ICON_FA_MINUS         "\xef\x81\xa8"
#define ICON_FA_EYE           "\xef\x81\xae"
#define ICON_FA_BELL          "\xef\x83\xb3"
#define ICON_MIN_FA           0xf000
#define ICON_MAX_FA           0xf999
#endif

namespace Settings {
    inline int MenuKey = VK_INSERT;
}

bool IsRobloxVisible();
extern bool showMenu;

namespace Styles {
    struct ColorScheme {
        ImVec4 Accent, AccentHover, AccentActive;
        ImVec4 BgMain, BgChild, BgPopup, Border;
        ImVec4 Text, TextDim, TextBright;
    };

    inline const ColorScheme BlackTheme = {
        ImColor(59, 130, 246, 255),
        ImColor(96, 165, 250, 255),
        ImColor(37, 97, 207, 255),
        ImColor(18, 18, 20, 250),
        ImColor(24, 24, 27, 240),
        ImColor(28, 28, 31, 245),
        ImColor(39, 39, 42, 255),
        ImColor(228, 228, 231, 255),
        ImColor(161, 161, 170, 255),
        ImColor(255, 255, 255, 255)
    };

    inline ImVec4 Accent = BlackTheme.Accent;
    inline ImVec4 AccentHover = BlackTheme.AccentHover;
    inline ImVec4 AccentActive = BlackTheme.AccentActive;
    inline ImVec4 BgMain = BlackTheme.BgMain;
    inline ImVec4 BgChild = BlackTheme.BgChild;
    inline ImVec4 BgPopup = BlackTheme.BgPopup;
    inline ImVec4 Border = BlackTheme.Border;
    inline ImVec4 Text = BlackTheme.Text;
    inline ImVec4 TextDim = BlackTheme.TextDim;
    inline ImVec4 TextBright = BlackTheme.TextBright;

    void ApplyTheme(int themeIndex = 5);

    struct AnimState { float Alpha = 0.f; };
    inline std::map<ImGuiID, AnimState> Anims;
    inline std::unordered_map<ImGuiID, float> ScrollVelocity;

    struct TabCollapseState {
        bool collapsed = false;
        float animProgress = 1.0f;
        float targetProgress = 1.0f;
    };
    inline std::map<int, TabCollapseState> TabCollapsibleStates;

    struct ChildCollapseState {
        bool collapsed = false;
        float progress = 1.0f;
        float originalHeight = 0.0f;
    };
    inline std::map<ImGuiID, ChildCollapseState> ChildStates;

    struct KeybindData {
        int key = 0;
        std::string functionName = "";
        std::atomic<bool>* toggleAtomic = nullptr;
    };
    inline std::map<std::string, KeybindData> Keybinds;

    inline float MenuAlpha = 0.0f;
    inline float MenuAlphaTarget = 0.0f;
    inline bool MenuVisible = false;

    struct TabIndicator {
        float curX = 0.0f, curY = 0.0f, curW = 0.0f, curH = 0.0f;
        float targetX = 0.0f, targetW = 0.0f;
    };
    inline TabIndicator TabInd;

    inline float ContentAlpha = 1.0f;
    inline float ContentTargetAlpha = 1.0f;
}

namespace UI {
    struct NotificationItem {
        std::string title;
        std::string message;
        bool state;
        float timeCreated;
        float duration;
    };
    inline std::vector<NotificationItem> g_Notifications;

    struct KeybindPopup {
        bool show = false;
        std::string functionName = "";
        std::atomic<bool>* toggleAtomic = nullptr;
        ImVec2 position = { 0, 0 };
        int currentKey = 0;
        bool waitingForKey = false;
        float waitStartTime = 0.0f;
    };
    inline KeybindPopup CurrentKeybindPopup;

    inline ImFont* TitleFont = nullptr;
    inline ImFont* HeaderFont = nullptr;
    inline ImFont* MonoFont = nullptr;
    inline float TitleFontSize = 26.0f;
    inline float HeaderFontSize = 17.0f;

    ImU32 GetColor(const ImVec4& color, float alpha_mul = 1.0f);
    void SetupStyle();
    void LoadFonts(ImGuiIO& io);
    void DrawGradientHeader(const ImVec2& pos, const ImVec2& size, float intensity = 1.0f);
    float Ease(float t);
    void UpdateAnimations(float dt);
    void SetMenuVisible(bool visible);
    float GetMenuAlpha();
    bool IsMenuVisible();
    void SetTabIndicatorTarget(const ImVec2& pos, const ImVec2& size);
    void DrawTabIndicator(ImDrawList* dl, float alpha = 1.0f);
    void TriggerTabTransition(int fromTab, int toTab);
    float GetContentAlpha();
    void DrawThinScrollbar();
    bool Tab(const char* label, bool selected, int tabIndex);
    void AnimatedSeparator(float thickness = 1.0f, float glowIntensity = 0.5f);
    bool IsTabContentVisible(int tabIndex);
    bool SliderFloat(const char* label, float* v, float v_min, float v_max, const char* format = "%.1f");

    bool Checkbox(const char* label, std::atomic<bool>& atomicVal);

    bool BeginCollapsibleChild(const char* label, float fullHeight);
    void EndCollapsibleChild();

    void ProcessKeybinds();
    std::string VKToString(int vk);
    void RenderKeybindPopup();

    void AddNotification(const std::string& title, const std::string& message, bool state);
    void RenderNotifications();
}