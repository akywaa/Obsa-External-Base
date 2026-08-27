#include "UI.h"

void Styles::ApplyTheme(int themeIndex) {
    Accent = BlackTheme.Accent;
    AccentHover = BlackTheme.AccentHover;
    AccentActive = BlackTheme.AccentActive;
    BgMain = BlackTheme.BgMain;
    BgChild = BlackTheme.BgChild;
    BgPopup = BlackTheme.BgPopup;
    Border = BlackTheme.Border;
    Text = BlackTheme.Text;
    TextDim = BlackTheme.TextDim;
    TextBright = BlackTheme.TextBright;

    ImGuiStyle& style = ImGui::GetStyle();
    style.Colors[ImGuiCol_WindowBg] = BgMain;
    style.Colors[ImGuiCol_ChildBg] = BgChild;
    style.Colors[ImGuiCol_PopupBg] = BgPopup;
    style.Colors[ImGuiCol_Text] = Text;
    style.Colors[ImGuiCol_TextDisabled] = TextDim;
    style.Colors[ImGuiCol_Border] = Border;
    style.Colors[ImGuiCol_Separator] = Border;
    style.Colors[ImGuiCol_SliderGrab] = ImVec4(0.86f, 0.86f, 0.88f, 1.0f);
    style.Colors[ImGuiCol_SliderGrabActive] = ImVec4(0.78f, 0.78f, 0.80f, 1.0f);
    style.Colors[ImGuiCol_CheckMark] = ImVec4(0.86f, 0.86f, 0.88f, 1.0f);
    style.Colors[ImGuiCol_FrameBg] = ImVec4(0.25f, 0.25f, 0.28f, 1.0f);
    style.Colors[ImGuiCol_FrameBgHovered] = ImVec4(0.30f, 0.30f, 0.35f, 1.0f);
    style.Colors[ImGuiCol_FrameBgActive] = ImVec4(0.35f, 0.35f, 0.40f, 1.0f);
    style.Colors[ImGuiCol_Button] = ImVec4(0.15f, 0.15f, 0.18f, 1.0f);
    style.Colors[ImGuiCol_ButtonHovered] = ImVec4(0.22f, 0.22f, 0.26f, 1.0f);
    style.Colors[ImGuiCol_ButtonActive] = ImVec4(0.28f, 0.28f, 0.32f, 1.0f);
}

namespace UI {

    ImU32 GetColor(const ImVec4& color, float alpha_mul) {
        ImVec4 c = color;
        c.w = std::clamp(c.w * alpha_mul, 0.0f, 1.0f);
        return ImGui::GetColorU32(c);
    }

    void SetupStyle() {
        ImGuiStyle& style = ImGui::GetStyle();
        style.WindowPadding = ImVec2(14, 14);
        style.WindowRounding = 4.0f;
        style.ChildRounding = 4.0f;
        style.FrameRounding = 3.0f;
        style.PopupRounding = 4.0f;
        style.ScrollbarSize = 8.0f;
        style.ScrollbarRounding = 4.0f;
        style.ItemSpacing = ImVec2(12, 10);
        style.ItemInnerSpacing = ImVec2(8, 6);
        style.GrabMinSize = 14.0f;
        style.GrabRounding = 3.0f;
        style.FrameBorderSize = 1.0f;

        Styles::ApplyTheme(5);
    }

    void LoadFonts(ImGuiIO& io) {
        static const ImWchar icons_ranges[] = { ICON_MIN_FA, ICON_MAX_FA, 0 };
        ImFontConfig icons_config;
        icons_config.MergeMode = true;
        icons_config.PixelSnapH = true;
        icons_config.FontDataOwnedByAtlas = false;

        char winDir[MAX_PATH];
        GetWindowsDirectoryA(winDir, MAX_PATH);
        std::string fontsDir = std::string(winDir) + "\\Fonts\\";
        std::string segoePath = fontsDir + "segoeui.ttf";
        std::string consolaPath = fontsDir + "consola.ttf";

        io.Fonts->AddFontFromFileTTF(segoePath.c_str(), 16.0f);
        io.Fonts->AddFontFromMemoryTTF((void*)FontAwesome_data, FontAwesome_size, 14.0f, &icons_config, icons_ranges);

        TitleFont = io.Fonts->AddFontFromFileTTF(segoePath.c_str(), 28.0f);
        io.Fonts->AddFontFromMemoryTTF((void*)FontAwesome_data, FontAwesome_size, 24.0f, &icons_config, icons_ranges);

        HeaderFont = io.Fonts->AddFontFromFileTTF(segoePath.c_str(), 18.0f);
        io.Fonts->AddFontFromMemoryTTF((void*)FontAwesome_data, FontAwesome_size, 16.0f, &icons_config, icons_ranges);

        MonoFont = io.Fonts->AddFontFromFileTTF(consolaPath.c_str(), 15.0f);

        if (!TitleFont)  TitleFont  = io.Fonts->Fonts.Size > 0 ? io.Fonts->Fonts[0] : nullptr;
        if (!HeaderFont) HeaderFont = io.Fonts->Fonts.Size > 0 ? io.Fonts->Fonts[0] : nullptr;
        if (!MonoFont)   MonoFont   = io.Fonts->Fonts.Size > 0 ? io.Fonts->Fonts[0] : nullptr;
    }

    void DrawGradientHeader(const ImVec2& pos, const ImVec2& size, float intensity) {
        ImDrawList* dl = ImGui::GetWindowDrawList();
        dl->AddRectFilled(pos, ImVec2(pos.x + size.x, pos.y + size.y), GetColor(Styles::BgChild));
        dl->AddLine(ImVec2(pos.x, pos.y + size.y), ImVec2(pos.x + size.x, pos.y + size.y), GetColor(Styles::Border), 1.0f);
    }

    float Ease(float t) {
        if (t <= 0.0f) return 0.0f;
        if (t >= 1.0f) return 1.0f;
        return t * t * (3.0f - 2.0f * t);
    }

    void UpdateAnimations(float dt) {
        Styles::TabInd.curX = ImLerp(Styles::TabInd.curX, Styles::TabInd.targetX, dt * 15.0f);
        Styles::TabInd.curW = ImLerp(Styles::TabInd.curW, Styles::TabInd.targetW, dt * 15.0f);
        Styles::ContentAlpha = ImLerp(Styles::ContentAlpha, Styles::ContentTargetAlpha, dt * 8.0f);

        if (Styles::MenuAlphaTarget > Styles::MenuAlpha)
            Styles::MenuAlpha = ImLerp(Styles::MenuAlpha, Styles::MenuAlphaTarget, dt * 12.0f);
        else
            Styles::MenuAlpha = Styles::MenuAlphaTarget;

        for (auto& pair : Styles::TabCollapsibleStates) {
            pair.second.animProgress = ImLerp(pair.second.animProgress, pair.second.targetProgress, dt * 12.0f);
        }
        for (auto& pair : Styles::ChildStates) {
            float targetProgress = pair.second.collapsed ? 0.0f : 1.0f;
            pair.second.progress = ImLerp(pair.second.progress, targetProgress, dt * 18.0f);
        }
    }

    void SetMenuVisible(bool visible) {
        Styles::MenuVisible = visible;
        Styles::MenuAlphaTarget = visible ? 1.0f : 0.0f;
    }

    float GetMenuAlpha() { return Styles::MenuAlpha; }
    bool IsMenuVisible() { return Styles::MenuVisible; }

    void SetTabIndicatorTarget(const ImVec2& pos, const ImVec2& size) {
        Styles::TabInd.targetX = pos.x;
        Styles::TabInd.curY = pos.y;
        Styles::TabInd.curH = size.y;
        Styles::TabInd.targetW = size.x;
    }

    void DrawTabIndicator(ImDrawList* dl, float alpha) {
        if (!dl) return;
        ImU32 col = UI::GetColor(Styles::Accent, alpha * 0.95f);
        dl->AddRectFilled(ImVec2(Styles::TabInd.curX + 2.0f, Styles::TabInd.curY + 2.0f),
            ImVec2(Styles::TabInd.curX + Styles::TabInd.curW - 2.0f, Styles::TabInd.curY + Styles::TabInd.curH - 2.0f), col, 4.0f);
    }

    void TriggerTabTransition(int fromTab, int toTab) {
        Styles::ContentAlpha = 0.0f;
        Styles::ContentTargetAlpha = 1.0f;
        Styles::TabCollapsibleStates[toTab].animProgress = 0.0f;
        Styles::TabCollapsibleStates[toTab].targetProgress = 1.0f;
    }

    float GetContentAlpha() { return Styles::ContentAlpha; }

    void DrawThinScrollbar() {
        ImGuiWindow* window = ImGui::GetCurrentWindow();
        if (!window || window->ScrollMax.y <= 0.0f) return;
        ImDrawList* dl = window->DrawList;
        float scrollY = window->Scroll.y;
        float scrollMax = window->ScrollMax.y;
        ImVec2 wp = window->Pos;
        ImVec2 ws = window->Size;
        float barWidth = 6.0f;
        float pad = 6.0f;
        float x = wp.x + ws.x - pad - barWidth;
        float y = wp.y + pad;
        float h = ws.y - pad * 2.0f;
        float thumbH = (std::max)(14.0f, h * (ws.y / (ws.y + scrollMax)));
        float thumbY = y + (h - thumbH) * (scrollY / scrollMax);

        dl->AddRectFilled(ImVec2(x, y), ImVec2(x + barWidth, y + h), IM_COL32(24, 24, 28, 120), barWidth / 2.0f);
        ImU32 thumbCol = UI::GetColor(Styles::Accent, 0.35f);
        dl->AddRectFilled(ImVec2(x + 1.0f, thumbY), ImVec2(x + barWidth - 1.0f, thumbY + thumbH), thumbCol, barWidth / 2.0f);
    }

    bool Tab(const char* label, bool selected, int tabIndex) {
        ImGuiWindow* window = ImGui::GetCurrentWindow();
        if (window->SkipItems) return false;

        ImGuiContext& g = *GImGui;
        const ImGuiID id = window->GetID(label);
        const ImVec2 pos = window->DC.CursorPos;
        const ImVec2 size = ImVec2(136, 32);
        const ImRect bb(pos, ImVec2(pos.x + size.x, pos.y + size.y));

        ImGui::ItemSize(size);
        if (!ImGui::ItemAdd(bb, id)) return false;

        bool hovered, held;
        bool pressed = ImGui::ButtonBehavior(bb, id, &hovered, &held);

        ImU32 bgCol = UI::GetColor(Styles::BgChild, selected ? 0.25f : (hovered ? 0.10f : 0.0f));
        window->DrawList->AddRectFilled(bb.Min, bb.Max, bgCol, 4.0f);

        if (selected) {
            window->DrawList->AddRectFilled(
                ImVec2(bb.Min.x + 4.0f, bb.Min.y + 6.0f),
                ImVec2(bb.Min.x + 7.0f, bb.Max.y - 6.0f),
                UI::GetColor(Styles::Accent, 1.0f), 2.0f);
            SetTabIndicatorTarget(bb.Min, ImVec2(bb.GetWidth(), bb.GetHeight()));
        }

        ImU32 textCol = UI::GetColor(selected ? Styles::TextBright : (hovered ? Styles::Text : Styles::TextDim));
        ImVec2 textPos = ImVec2(bb.Min.x + 16.0f, bb.Min.y + (bb.GetHeight() - 16.0f) * 0.5f);
        window->DrawList->AddText(textPos, textCol, label);

        if (pressed) {
            TriggerTabTransition(0, tabIndex);
            return true;
        }
        return false;
    }

    void AnimatedSeparator(float thickness, float glowIntensity) {
        ImGuiWindow* window = ImGui::GetCurrentWindow();
        if (window->SkipItems) return;
        ImVec2 pos = window->DC.CursorPos;
        float width = ImGui::GetContentRegionAvail().x;
        ImDrawList* dl = window->DrawList;
        dl->AddLine(ImVec2(pos.x, pos.y + thickness * 0.5f), ImVec2(pos.x + width, pos.y + thickness * 0.5f), GetColor(Styles::Border, 0.5f), thickness);
        ImGui::Dummy(ImVec2(0, thickness + 4.0f));
    }

    bool IsTabContentVisible(int tabIndex) {
        if (Styles::TabCollapsibleStates.find(tabIndex) == Styles::TabCollapsibleStates.end()) return true;
        return Styles::TabCollapsibleStates[tabIndex].animProgress > 0.01f;
    }

    bool SliderFloat(const char* label, float* v, float v_min, float v_max, const char* format) {
        ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.12f, 0.12f, 0.14f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, ImVec4(0.16f, 0.16f, 0.18f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_FrameBgActive, ImVec4(0.20f, 0.20f, 0.24f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_SliderGrab, Styles::Accent);
        ImGui::PushStyleColor(ImGuiCol_SliderGrabActive, Styles::AccentActive);
        ImGui::PushStyleColor(ImGuiCol_Text, Styles::Text);

        ImGui::Text("%s", label);
        ImGui::SetCursorPosY(ImGui::GetCursorPosY() - 2);
        bool value_changed = ImGui::SliderFloat(std::string("##").append(label).c_str(), v, v_min, v_max, format);

        ImGui::PopStyleColor(6);
        return value_changed;
    }

    bool Checkbox(const char* label, std::atomic<bool>& atomicVal) {
        ImGuiWindow* window = ImGui::GetCurrentWindow();
        if (window->SkipItems) return false;

        ImGuiContext& g = *GImGui;
        const ImGuiID id = window->GetID(label);
        const float w = ImGui::GetContentRegionAvail().x;
        const float h = 26.0f;
        const ImVec2 pos = window->DC.CursorPos;
        const ImRect total_bb(pos, ImVec2(pos.x + w, pos.y + h));

        ImGui::ItemSize(total_bb);
        if (!ImGui::ItemAdd(total_bb, id)) return false;

        bool currentVal = atomicVal.load();

        bool hovered, held;
        bool pressed = ImGui::ButtonBehavior(total_bb, id, &hovered, &held);

        if (pressed) {
            currentVal = !currentVal;
            atomicVal.store(currentVal);
        }

        if (hovered && ImGui::IsMouseClicked(ImGuiMouseButton_Middle)) {
            CurrentKeybindPopup.show = true;
            CurrentKeybindPopup.functionName = label;
            CurrentKeybindPopup.toggleAtomic = &atomicVal;
            CurrentKeybindPopup.position = ImGui::GetMousePos();
            CurrentKeybindPopup.currentKey = 0;
            CurrentKeybindPopup.waitingForKey = false;

            if (Styles::Keybinds.find(label) != Styles::Keybinds.end()) {
                CurrentKeybindPopup.currentKey = Styles::Keybinds[label].key;
            }
        }

        float& anim = Styles::Anims[id].Alpha;
        anim = ImLerp(anim, currentVal ? 1.0f : 0.0f, g.IO.DeltaTime * 14.0f);
        float e = UI::Ease(anim);

        float checkboxSize = 16.0f;
        ImVec2 checkboxPos = ImVec2(total_bb.Max.x - checkboxSize - 5, total_bb.Min.y + 5);

        ImU32 bgColor = ImGui::GetColorU32(ImLerp(Styles::BgChild, Styles::Accent, e));
        ImU32 borderColor = (e > 0.01f) ? bgColor : (hovered ? UI::GetColor(Styles::AccentHover) : UI::GetColor(Styles::Border));

        window->DrawList->AddRectFilled(checkboxPos, ImVec2(checkboxPos.x + checkboxSize, checkboxPos.y + checkboxSize), bgColor, 3.0f);
        window->DrawList->AddRect(checkboxPos, ImVec2(checkboxPos.x + checkboxSize, checkboxPos.y + checkboxSize), borderColor, 3.0f, 0, 1.0f);

        if (e > 0.05f) {
            ImU32 checkColor = IM_COL32(255, 255, 255, (int)(255 * e));
            ImVec2 checkSize = ImGui::CalcTextSize(ICON_FA_CHECK);
            ImVec2 checkPos = ImVec2(
                checkboxPos.x + (checkboxSize - checkSize.x) * 0.5f,
                checkboxPos.y + (checkboxSize - checkSize.y) * 0.5f - 1.0f
            );
            window->DrawList->AddText(ImGui::GetFont(), ImGui::GetFontSize(), checkPos, checkColor, ICON_FA_CHECK);
        }

        std::string displayText = label;
        if (Styles::Keybinds.find(label) != Styles::Keybinds.end() && Styles::Keybinds[label].key != 0) {
            displayText += " [" + VKToString(Styles::Keybinds[label].key) + "]";
        }

        ImU32 textColor = currentVal ? UI::GetColor(Styles::TextBright) : UI::GetColor(hovered ? Styles::Text : Styles::TextDim);
        window->DrawList->AddText(ImVec2(total_bb.Min.x, total_bb.Min.y + 5), textColor, displayText.c_str());

        return pressed;
    }

    bool BeginCollapsibleChild(const char* label, float fullHeight) {
        ImGuiWindow* window = ImGui::GetCurrentWindow();
        ImGuiID id = window->GetID(label);
        auto& state = Styles::ChildStates[id];

        state.originalHeight = fullHeight;

        float target = state.collapsed ? 0.0f : 1.0f;
        float animSpeed = 16.0f;
        state.progress = ImLerp(state.progress, target, ImGui::GetIO().DeltaTime * animSpeed);

        float headerHeight = 32.0f;
        float totalHeight = headerHeight + (state.originalHeight * state.progress);

        ImGui::BeginChild(std::string(label).append("##section").c_str(), ImVec2(0, totalHeight), true);

        ImVec2 headerStart = ImGui::GetCursorScreenPos();
        ImVec2 headerSize = ImVec2(ImGui::GetContentRegionAvail().x, headerHeight - 4.0f);

        ImDrawList* dl = ImGui::GetWindowDrawList();
        bool isHovered = false;

        ImGui::SetCursorScreenPos(headerStart);
        ImGui::InvisibleButton(std::string(label).append("##header_btn").c_str(), headerSize);
        isHovered = ImGui::IsItemHovered();

        if (ImGui::IsItemClicked()) {
            state.collapsed = !state.collapsed;
        }

        ImU32 headerBg = isHovered ? UI::GetColor(Styles::BgChild, 0.9f) : UI::GetColor(Styles::BgChild, 0.4f);
        dl->AddRectFilled(headerStart, ImVec2(headerStart.x + headerSize.x, headerStart.y + headerSize.y), headerBg, 4.0f);

        if (isHovered) {
            dl->AddRect(headerStart, ImVec2(headerStart.x + headerSize.x, headerStart.y + headerSize.y), UI::GetColor(Styles::Border, 0.8f), 4.0f, 0, 1.0f);
        }

        ImVec2 arrowCenter = ImVec2(headerStart.x + headerSize.x - 18, headerStart.y + headerSize.y * 0.5f);
        ImFont* iconFont = ImGui::GetFont();
        const char* arrowIcon = state.collapsed ? ICON_FA_PLUS : ICON_FA_MINUS;
        ImU32 iconColor = UI::GetColor(state.collapsed ? Styles::TextDim : Styles::Accent);
        ImVec2 iconSize = iconFont->CalcTextSizeA(ImGui::GetFontSize(), FLT_MAX, -1.0f, arrowIcon);
        ImVec2 iconPos = ImVec2(arrowCenter.x - iconSize.x * 0.5f, arrowCenter.y - iconSize.y * 0.5f);
        dl->AddText(iconFont, ImGui::GetFontSize(), iconPos, iconColor, arrowIcon);

        ImVec2 textPos = ImVec2(headerStart.x + 12, headerStart.y + (headerSize.y - 16) * 0.5f);
        ImU32 textColor = UI::GetColor(isHovered ? Styles::TextBright : Styles::Text);
        dl->AddText(textPos, textColor, label);

        ImGui::SetCursorScreenPos(ImVec2(headerStart.x, headerStart.y + headerHeight));
        ImGui::Dummy(ImVec2(0, 0));

        if (state.progress > 0.01f) {
            ImGui::Separator();
            ImGui::Spacing();
        }

        if (state.progress < 0.01f) {
            ImGui::EndChild();
            return false;
        }

        ImGui::PushStyleVar(ImGuiStyleVar_Alpha, state.progress);
        return true;
    }

    void EndCollapsibleChild() {
        ImGui::PopStyleVar();
        ImGui::EndChild();
    }

    void AddNotification(const std::string& title, const std::string& message, bool state) {
        NotificationItem item;
        item.title = title;
        item.message = message;
        item.state = state;
        item.timeCreated = (float)ImGui::GetTime();
        item.duration = 2.5f;
        g_Notifications.push_back(item);
    }

    void RenderNotifications() {
        if (g_Notifications.empty()) return;

        ImDrawList* fg = ImGui::GetForegroundDrawList();
        ImGuiIO& io = ImGui::GetIO();
        float currentTime = (float)ImGui::GetTime();

        float cardWidth = 240.0f;
        float cardHeight = 48.0f;
        float padding = 16.0f;
        float currentY = io.DisplaySize.y - padding - cardHeight;

        for (int i = (int)g_Notifications.size() - 1; i >= 0; --i) {
            auto& notif = g_Notifications[i];
            float elapsed = currentTime - notif.timeCreated;

            if (elapsed > notif.duration) {
                g_Notifications.erase(g_Notifications.begin() + i);
                continue;
            }

            float alpha = 1.0f;
            if (elapsed < 0.25f) alpha = elapsed / 0.25f;
            else if (elapsed > notif.duration - 0.4f) alpha = (notif.duration - elapsed) / 0.4f;
            alpha = std::clamp(alpha, 0.0f, 1.0f);

            float slide = (1.0f - UI::Ease(alpha)) * 35.0f;
            float currentX = io.DisplaySize.x - padding - cardWidth + slide;

            ImVec2 pMin = ImVec2(currentX, currentY);
            ImVec2 pMax = ImVec2(currentX + cardWidth, currentY + cardHeight);

            fg->AddRectFilled(pMin, pMax, UI::GetColor(Styles::BgChild, 0.95f * alpha), 6.0f);
            fg->AddRect(pMin, pMax, UI::GetColor(Styles::Border, 0.7f * alpha), 6.0f, 0, 1.0f);

            ImU32 accentBar = notif.state ? UI::GetColor(Styles::Accent, alpha) : IM_COL32(230, 70, 70, (int)(255 * alpha));
            fg->AddRectFilled(pMin, ImVec2(pMin.x + 3.0f, pMax.y), accentBar, 6.0f, ImDrawFlags_RoundCornersLeft);

            ImVec2 iconPos = ImVec2(pMin.x + 12.0f, pMin.y + (cardHeight - 16.0f) * 0.5f);
            fg->AddText(UI::HeaderFont ? UI::HeaderFont : ImGui::GetFont(), 15.0f, iconPos, UI::GetColor(Styles::Accent, alpha), ICON_FA_BELL);

            ImVec2 titlePos = ImVec2(pMin.x + 34.0f, pMin.y + 8.0f);
            fg->AddText(titlePos, UI::GetColor(Styles::TextBright, alpha), notif.title.c_str());

            ImVec2 msgPos = ImVec2(pMin.x + 34.0f, pMin.y + 24.0f);
            ImU32 statusColor = notif.state ? UI::GetColor(Styles::AccentHover, alpha) : IM_COL32(220, 100, 100, (int)(230 * alpha));
            fg->AddText(msgPos, statusColor, notif.message.c_str());

            currentY -= (cardHeight + 8.0f);
        }
    }

    void ProcessKeybinds() {
        if (!IsRobloxVisible()) return;

        for (auto& [functionName, kb] : Styles::Keybinds) {
            if (kb.key != 0 && kb.toggleAtomic != nullptr) {
                if (GetAsyncKeyState(kb.key) & 1) {
                    bool newState = !kb.toggleAtomic->load();
                    kb.toggleAtomic->store(newState);
                    AddNotification(kb.functionName, newState ? "Enabled" : "Disabled", newState);
                }
            }
        }
    }

    std::string VKToString(int vk) {
        switch (vk) {
        case VK_LBUTTON: return "LMB";
        case VK_RBUTTON: return "RMB";
        case VK_MBUTTON: return "MMB";
        case VK_BACK: return "Backspace";
        case VK_TAB: return "Tab";
        case VK_RETURN: return "Enter";
        case VK_SHIFT: return "Shift";
        case VK_CONTROL: return "Ctrl";
        case VK_MENU: return "Alt";
        case VK_PAUSE: return "Pause";
        case VK_CAPITAL: return "Caps";
        case VK_ESCAPE: return "Esc";
        case VK_SPACE: return "Space";
        case VK_INSERT: return "Insert";
        case VK_DELETE: return "Delete";
        default:
            if (vk >= 'A' && vk <= 'Z') return std::string(1, (char)vk);
            if (vk >= '0' && vk <= '9') return std::string(1, (char)vk);
            if (vk >= VK_F1 && vk <= VK_F12) return "F" + std::to_string(vk - VK_F1 + 1);
            return "Key " + std::to_string(vk);
        }
    }

    void RenderKeybindPopup() {
        if (!CurrentKeybindPopup.show) return;

        ImGuiIO& io = ImGui::GetIO();
        float popupW = 270.0f;
        float popupH = 120.0f;
        ImVec2 pos = CurrentKeybindPopup.position;
        if (pos.x + popupW > io.DisplaySize.x - 20.0f) pos.x = io.DisplaySize.x - popupW - 20.0f;
        if (pos.y + popupH > io.DisplaySize.y - 20.0f) pos.y = io.DisplaySize.y - popupH - 20.0f;
        if (pos.x < 20.0f) pos.x = 20.0f;
        if (pos.y < 20.0f) pos.y = 20.0f;

        ImGui::SetNextWindowPos(pos, ImGuiCond_Appearing);
        ImGui::SetNextWindowSize(ImVec2(popupW, 0), ImGuiCond_Always);

        ImGuiWindowFlags flags = ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse |
            ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings;

        if (ImGui::Begin((ICON_FA_KEYBOARD " Keybind Setup"), &CurrentKeybindPopup.show, flags)) {
            ImGui::TextColored(Styles::Accent, "Function: %s", CurrentKeybindPopup.functionName.c_str());
            ImGui::Separator();
            ImGui::Spacing();

            if (CurrentKeybindPopup.waitingForKey) {
                ImGui::TextColored(ImVec4(1.0f, 0.85f, 0.2f, 1.0f), ICON_FA_HAND " Press key on keyboard...");
                ImGui::Spacing();

                if (ImGui::GetTime() - CurrentKeybindPopup.waitStartTime > 0.15f) {
                    for (int key = 4; key <= 255; key++) {
                        if (key == VK_LBUTTON || key == VK_RBUTTON || key == VK_MBUTTON) continue;

                        if (GetAsyncKeyState(key) & 0x8000) {
                            CurrentKeybindPopup.currentKey = key;
                            CurrentKeybindPopup.waitingForKey = false;
                            break;
                        }
                    }
                }

                if (ImGui::Button("Cancel", ImVec2(-1, 26))) {
                    CurrentKeybindPopup.waitingForKey = false;
                }
            }
            else {
                std::string keyName = (CurrentKeybindPopup.currentKey != 0) ? VKToString(CurrentKeybindPopup.currentKey) : "None";
                ImGui::Text("Bound Key: %s", keyName.c_str());
                ImGui::Spacing();

                if (ImGui::Button(ICON_FA_KEYBOARD " Set Key", ImVec2(80, 26))) {
                    CurrentKeybindPopup.waitingForKey = true;
                    CurrentKeybindPopup.waitStartTime = (float)ImGui::GetTime();
                }
                ImGui::SameLine();
                if (ImGui::Button(ICON_FA_TRASH " Clear", ImVec2(75, 26))) {
                    CurrentKeybindPopup.currentKey = 0;
                }
                ImGui::SameLine();
                if (ImGui::Button(ICON_FA_CHECK " Apply", ImVec2(-1, 26))) {
                    if (CurrentKeybindPopup.currentKey != 0) {
                        Styles::Keybinds[CurrentKeybindPopup.functionName] = {
                            CurrentKeybindPopup.currentKey,
                            CurrentKeybindPopup.functionName,
                            CurrentKeybindPopup.toggleAtomic
                        };
                    }
                    else {
                        Styles::Keybinds.erase(CurrentKeybindPopup.functionName);
                    }
                    CurrentKeybindPopup.show = false;
                }
            }
        }
        ImGui::End();
    }

} // namespace UI