#include "Overlay.h"
#include "../UI/UI.h"
#include "../Common/Config.h"
#include "../Common/GameState.h"
#include "../Core/OffsetsSync.h"
#include <dwmapi.h>
#include <iostream>

#include "imgui_impl_win32.h"
#include "imgui_impl_dx11.h"

Overlay g_Overlay;
bool toggleConsoleFlag = false;
bool toggleMenuFlag = false;

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam)) return true;
    if (msg == WM_DESTROY) { PostQuitMessage(0); return 0; }
    return DefWindowProc(hWnd, msg, wParam, lParam);
}

bool Overlay::InitializeWindow() {
    WNDCLASSEX wc = { sizeof(WNDCLASSEX), CS_CLASSDC, WndProc, 0L, 0L, GetModuleHandle(NULL), NULL, NULL, NULL, NULL, L"Overlay", NULL };
    RegisterClassEx(&wc);

    screenWidth = GetSystemMetrics(SM_CXSCREEN);
    screenHeight = GetSystemMetrics(SM_CYSCREEN);

    hwnd = CreateWindowEx(WS_EX_TOPMOST | WS_EX_TRANSPARENT | WS_EX_LAYERED | WS_EX_TOOLWINDOW,
        wc.lpszClassName, L"Overlay", WS_POPUP, 0, 0, screenWidth, screenHeight, NULL, NULL, wc.hInstance, NULL);

    SetLayeredWindowAttributes(hwnd, 0, 255, LWA_ALPHA);
    SetWindowDisplayAffinity(hwnd, WDA_EXCLUDEFROMCAPTURE);
    MARGINS margins = { -1 };
    DwmExtendFrameIntoClientArea(hwnd, &margins);

    return hwnd != NULL;
}

bool Overlay::InitializeD3D() {
    DXGI_SWAP_CHAIN_DESC sd;
    ZeroMemory(&sd, sizeof(sd));
    sd.BufferCount = 2;
    sd.BufferDesc.Width = 0;
    sd.BufferDesc.Height = 0;
    sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    sd.BufferDesc.RefreshRate.Numerator = 60;
    sd.BufferDesc.RefreshRate.Denominator = 1;
    sd.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.OutputWindow = hwnd;
    sd.SampleDesc.Count = 1;
    sd.SampleDesc.Quality = 0;
    sd.Windowed = TRUE;
    sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

    D3D_FEATURE_LEVEL featureLevel;
    const D3D_FEATURE_LEVEL featureLevelArray[2] = { D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_0 };
    D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, featureLevelArray, 2, D3D11_SDK_VERSION, &sd, &pSwapChain, &pd3dDevice, &featureLevel, &pd3dDeviceContext);
    CreateRenderTarget();

    ShowWindow(hwnd, SW_SHOWDEFAULT);
    UpdateWindow(hwnd);
    return true;
}

void Overlay::CreateRenderTarget() {
    ID3D11Texture2D* pBackBuffer;
    pSwapChain->GetBuffer(0, IID_PPV_ARGS(&pBackBuffer));
    pd3dDevice->CreateRenderTargetView(pBackBuffer, nullptr, &mainRenderTargetView);
    pBackBuffer->Release();
}

void Overlay::CleanupRenderTarget() {
    if (mainRenderTargetView) { mainRenderTargetView->Release(); mainRenderTargetView = nullptr; }
}

void Overlay::Cleanup() {
    CleanupRenderTarget();
    if (pSwapChain) pSwapChain->Release();
    if (pd3dDeviceContext) pd3dDeviceContext->Release();
    if (pd3dDevice) pd3dDevice->Release();
    DestroyWindow(hwnd);
    UnregisterClass(L"Overlay", GetModuleHandle(NULL));
}

void Overlay::RenderMenu(bool& menuOpen) {
    if (menuOpen || UI::GetMenuAlpha() > 0.01f) {
        ImGui::SetNextWindowSize(ImVec2(850, 520), ImGuiCond_Once);
        ImGui::PushStyleVar(ImGuiStyleVar_Alpha, UI::GetMenuAlpha());

        ImGui::Begin("Obsa External Premium", nullptr, ImGuiWindowFlags_NoDecoration);

        ImVec2 p = ImGui::GetWindowPos();
        ImVec2 s = ImGui::GetWindowSize();
        ImDrawList* draw = ImGui::GetWindowDrawList();

        UI::DrawGradientHeader(ImVec2(p.x, p.y), ImVec2(s.x, 48.0f));
        draw->AddRect(ImVec2(p.x, p.y), ImVec2(p.x + s.x, p.y + s.y), UI::GetColor(Styles::Border, 1.0f), 4.0f, 0, 1.0f);

        {
            ImFont* titleFont = UI::TitleFont ? UI::TitleFont : ImGui::GetFont();
            ImFont* smallFont = UI::HeaderFont ? UI::HeaderFont : ImGui::GetFont();
            float obsaSize = UI::TitleFontSize;
            float extSize = UI::HeaderFontSize * 0.95f;
            float obsaW = titleFont->CalcTextSizeA(obsaSize, FLT_MAX, -1.0f, "obsa").x;
            float startX = p.x + 14.0f;
            ImVec2 titlePos = ImVec2(startX, p.y + 9.0f);

            draw->AddText(titleFont, obsaSize, titlePos, UI::GetColor(Styles::TextBright, 1.0f), "obsa");
            ImVec2 extPos = ImVec2(startX + obsaW + 7.0f, titlePos.y + (obsaSize - extSize) * 0.5f);
            draw->AddText(smallFont, extSize, extPos, UI::GetColor(Styles::TextDim, 1.0f), "external");
        }

        ImGui::SetCursorScreenPos(p);
        ImGui::InvisibleButton("##drag", ImVec2(s.x, 48.0f));
        if (ImGui::IsItemActive() && ImGui::IsMouseDragging(0)) {
            ImVec2 delta = ImGui::GetIO().MouseDelta;
            ImVec2 wpos = ImGui::GetWindowPos();
            ImGui::SetWindowPos(ImVec2(wpos.x + delta.x, wpos.y + delta.y));
        }

        float sidebarW = 160.0f;
        ImVec2 sidebarPos = ImVec2(p.x + 12.0f, p.y + 48.0f + 8.0f);
        ImVec2 sidebarSize = ImVec2(sidebarW - 24.0f, s.y - 48.0f - 16.0f);

        draw->AddRectFilled(sidebarPos, ImVec2(sidebarPos.x + sidebarSize.x, sidebarPos.y + sidebarSize.y), UI::GetColor(Styles::BgChild, 1.0f), 4.0f);
        draw->AddLine(ImVec2(sidebarPos.x + sidebarSize.x + 8.0f, sidebarPos.y + 8.0f),
            ImVec2(sidebarPos.x + sidebarSize.x + 8.0f, sidebarPos.y + sidebarSize.y - 8.0f),
            UI::GetColor(Styles::Border, 0.6f), 1.0f);

        ImGui::BeginChild("Sidebar", ImVec2(sidebarW, s.y - 48), ImGuiChildFlags_None, ImGuiWindowFlags_NoBackground);
        ImGui::SetCursorPos(ImVec2(6, 18));

        static int currentTab = 0;
        if (UI::Tab(ICON_FA_EYE " Visuals", currentTab == 0, 0)) { UI::TriggerTabTransition(currentTab, 0); currentTab = 0; }
        if (UI::Tab(ICON_FA_CIRCLE " World", currentTab == 1, 1)) { UI::TriggerTabTransition(currentTab, 1); currentTab = 1; }
        if (UI::Tab(ICON_FA_KEYBOARD " Local", currentTab == 2, 2)) { UI::TriggerTabTransition(currentTab, 2); currentTab = 2; }

        ImGui::EndChild();
        UI::DrawTabIndicator(draw, UI::GetContentAlpha());

        ImGui::SameLine();
        ImGui::BeginChild("Content", ImVec2(s.x - sidebarW - 24, s.y - 48), ImGuiChildFlags_None, ImGuiWindowFlags_None);
        ImGui::PushStyleVar(ImGuiStyleVar_Alpha, UI::GetContentAlpha());

        if (currentTab == 0 && UI::IsTabContentVisible(0)) {
            if (UI::BeginCollapsibleChild("ESP Settings", 340.0f)) {
                UI::Checkbox("Enable ESP", cfg::esp_enabled);
                if (cfg::esp_enabled.load()) {
                    UI::AnimatedSeparator();
                    UI::Checkbox("Draw Boxes", cfg::esp_boxes);
                    UI::Checkbox("Draw Names", cfg::esp_names);
                    UI::Checkbox("Draw Health", cfg::esp_health);
                    UI::Checkbox("Draw Distance", cfg::esp_distance);
                    UI::Checkbox("Draw Tracers", cfg::esp_lines);
                    UI::Checkbox("Draw Skeleton", cfg::esp_skeleton);
                    UI::Checkbox("Draw Head Dot", cfg::esp_head);
                    ImGui::Spacing();
                    ImGui::TextColored(Styles::TextDim, "Colors");
                    ImGui::ColorEdit3("ESP Color", cfg::esp_color);
                    if (cfg::esp_head.load()) {
                        ImGui::ColorEdit3("Head Dot Color", cfg::esp_head_color);
                    }
                }
                UI::EndCollapsibleChild();
            }
            ImGui::Spacing();
            if (UI::BeginCollapsibleChild("Radar Settings", 100.0f)) {
                UI::Checkbox("Enable 2D Radar", cfg::radar_enabled);
                if (cfg::radar_enabled.load()) {
                    float f_radar = cfg::radar_range.load();
                    if (UI::SliderFloat("Radar Range", &f_radar, 50.0f, 1000.0f, "%.0f Studs"))
                        cfg::radar_range.store(f_radar);
                }
                UI::EndCollapsibleChild();
            }
            ImGui::Spacing();
            if (UI::BeginCollapsibleChild("Version Management", 140.0f)) {
                ImGui::TextColored(Styles::TextDim, "Manual Version Input:");
                ImGui::PushItemWidth(-1);
                ImGui::InputText("##VersionInput", cfg::manual_version_buffer, IM_ARRAYSIZE(cfg::manual_version_buffer));
                ImGui::PopItemWidth();

                if (ImGui::Button("Set Custom Version", ImVec2(-1, 0))) {
                    std::string input(cfg::manual_version_buffer);
                    if (!input.empty() && IsVersionValid(input)) {
                        FetchOffsets(input);
                    }
                }
                if (ImGui::Button("Reset to Auto-Fetch", ImVec2(-1, 0))) {
                    FetchOffsets(GetLatestRobloxVersionHash());
                }
                UI::EndCollapsibleChild();
            }
        }
        else if (currentTab == 1 && UI::IsTabContentVisible(1)) {
            if (UI::BeginCollapsibleChild("Lighting Mods", 130.0f)) {
                UI::Checkbox("FullBright", cfg::fullbright_enabled);
                UI::AnimatedSeparator();
                UI::Checkbox("Custom Ambient", cfg::custom_ambient_enabled);
                if (cfg::custom_ambient_enabled.load()) {
                    ImGui::ColorEdit3("Ambient Color", cfg::custom_ambient_color);
                }
                UI::EndCollapsibleChild();
            }
        }
        else if (currentTab == 2 && UI::IsTabContentVisible(2)) {
            if (UI::BeginCollapsibleChild("Aimbot Settings", 220.0f)) {
                UI::Checkbox("Enable Legit Aimbot", cfg::aim_enabled);
                if (cfg::aim_enabled.load()) {
                    UI::AnimatedSeparator();
                    UI::Checkbox("Draw FOV Circle", cfg::aim_draw_fov);
                    
                    float f_fov = cfg::aim_fov.load();
                    if (UI::SliderFloat("FOV Radius", &f_fov, 10.0f, 400.0f, "%.0f px")) cfg::aim_fov.store(f_fov);
                    
                    float f_smooth = cfg::aim_smooth.load();
                    if (UI::SliderFloat("Smoothness", &f_smooth, 1.0f, 20.0f, "%.1f")) cfg::aim_smooth.store(f_smooth);

                    float f_sens = cfg::aim_sens.load();
                    if (UI::SliderFloat("Game Sensitivity", &f_sens, 0.1f, 2.0f, "%.2f")) cfg::aim_sens.store(f_sens);

                    ImGui::Spacing();
                    ImGui::TextColored(Styles::TextDim, "Ignore Names:");
                    ImGui::PushItemWidth(-1);
                    ImGui::InputText("##IgnoreList", cfg::aim_ignore_names, IM_ARRAYSIZE(cfg::aim_ignore_names));
                    ImGui::PopItemWidth();
                }
                UI::EndCollapsibleChild();
            }
            ImGui::Spacing();
            if (UI::BeginCollapsibleChild("Character & View", 380.0f)) {
                UI::Checkbox("WalkSpeed", cfg::walkspeed_enabled);
                if (cfg::walkspeed_enabled.load()) {
                    float f_ws = cfg::walkspeed_value.load();
                    if (UI::SliderFloat("Speed Value", &f_ws, 16.0f, 200.0f, "%.0f"))
                        cfg::walkspeed_value.store(f_ws);
                }
                UI::AnimatedSeparator();
                UI::Checkbox("Noclip (Walk through walls)", cfg::noclip_enabled);
                UI::AnimatedSeparator();
                UI::Checkbox("AirStuck (Hold ALT)", cfg::airstuck_enabled);
                UI::Checkbox("Infinite Jump (Spam Space)", cfg::infjump_enabled);
                UI::AnimatedSeparator();
                ImGui::TextColored(Styles::TextDim, "Teleport to Player");
                {
                    std::vector<const char*> comboNames;
                    auto snapNames = GameState::Get().GetSnapshot().playerNames;
                    for (const auto& name : snapNames) comboNames.push_back(name.c_str());
                    int idx = cfg::selected_player_idx.load();
                    if (idx >= (int)comboNames.size() && !comboNames.empty()) idx = (int)comboNames.size() - 1;

                    ImGui::PushItemWidth(180.0f);
                    if (comboNames.empty()) {
                        int dummy = 0;
                        ImGui::Combo("##TpTarget", &dummy, "No players found\0\0");
                    }
                    else {
                        if (ImGui::Combo("##TpTarget", &idx, comboNames.data(), (int)comboNames.size()))
                            cfg::selected_player_idx.store(idx);
                    }
                    ImGui::PopItemWidth();
                    ImGui::SameLine();
                    if (ImGui::Button("Teleport") && !comboNames.empty()) {
                        cfg::execute_player_tp.store(true);
                    }
                }
                UI::AnimatedSeparator();
                UI::Checkbox("Aspect Ratio (Stretch)", cfg::aspect_ratio_enabled);
                if (cfg::aspect_ratio_enabled.load()) {
                    float f_asp = cfg::aspect_ratio_value.load();
                    if (UI::SliderFloat("Resolution", &f_asp, 0.1f, 2.0f, "%.2f"))
                        cfg::aspect_ratio_value.store(f_asp);
                }
                UI::EndCollapsibleChild();
            }
        }

        UI::DrawThinScrollbar();
        ImGui::PopStyleVar();
        ImGui::EndChild();
        ImGui::End();
        ImGui::PopStyleVar();
    }
}
