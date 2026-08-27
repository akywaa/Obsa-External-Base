#include <iostream>
#include <thread>
#include <chrono>
#include <algorithm>

#include "Common/Config.h"
#include "Common/Crypto.h"
#include "Common/Math.h"
#include "Common/GameState.h"
#include "Core/Offsets.h"
#include "Core/OffsetsSync.h"
#include "Core/Memory.h"
#include "SDK/RobloxSDK.h"
#include "Features/Visuals.h"
#include "Features/Aimbot.h"
#include "Features/Movement.h"
#include "Features/World.h"
#include "Overlay/Overlay.h"
#include "UI/UI.h"

#include "imgui.h"
#include "imgui_impl_win32.h"
#include "imgui_impl_dx11.h"

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dwmapi.lib")
#pragma comment(lib, "wininet.lib")
#pragma comment(lib, "Version.lib")
#pragma comment(linker, "/SUBSYSTEM:windows /ENTRY:mainCRTStartup")

bool showMenu = false;

HHOOK hKeyboardHook = NULL;

LRESULT CALLBACK LowLevelKeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION && (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN)) {
        KBDLLHOOKSTRUCT* pKeyBoard = (KBDLLHOOKSTRUCT*)lParam;
        if ((pKeyBoard->flags & LLKHF_INJECTED) == 0) {
            if (pKeyBoard->vkCode == VK_END)    toggleConsoleFlag = true;
            if (pKeyBoard->vkCode == VK_INSERT) toggleMenuFlag = true;
        }
    }
    return CallNextHookEx(hKeyboardHook, nCode, wParam, lParam);
}



void BackgroundWorker() {
    while (true) {
        if (!mem.IsAttached() || mem.BaseAddress == 0) {
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
            continue;
        }

        uintptr_t fakeDataModel = mem.Read<uintptr_t>(mem.BaseAddress + offsets::FakeDataModelPointer);
        uintptr_t dataModel = fakeDataModel ? mem.Read<uintptr_t>(fakeDataModel + offsets::RealDataModel) : 0;
        uintptr_t visualEngine = mem.Read<uintptr_t>(mem.BaseAddress + offsets::VisualEnginePointer);

        if (dataModel && visualEngine) {
            bool isGameLoaded = mem.Read<bool>(dataModel + offsets::GameLoaded);

            if (isGameLoaded) {
                Matrix4 viewMatrix = mem.Read<Matrix4>(visualEngine + offsets::ViewMatrix);

                uintptr_t playersService = FindFirstClass(dataModel, "Players");
                uintptr_t lightingObj = FindFirstClass(dataModel, "Lighting");
                uintptr_t workspaceObj = mem.Read<uintptr_t>(dataModel + offsets::Workspace);
                if (!workspaceObj) workspaceObj = FindFirstClass(dataModel, "Workspace");

                UpdateLighting(lightingObj);

                uintptr_t localPlayer = 0;
                uintptr_t localChar = 0;
                Vector3 localPos = { 0, 0, 0 };

                if (playersService) {
                    localPlayer = mem.Read<uintptr_t>(playersService + offsets::LocalPlayer);
                    if (localPlayer) {
                        localChar = mem.Read<uintptr_t>(localPlayer + offsets::ModelInstance);
                        if (!localChar && workspaceObj) {
                            std::string localName = GetInstanceName(localPlayer);
                            if (!localName.empty()) localChar = FindFirstChild(workspaceObj, localName);
                        }
        
                    }
                }

                std::vector<PlayerEntity> newEntities;
                std::vector<std::string> newNames;

                if (playersService) {
                    static std::vector<uintptr_t> bgPlayers;
                    GetChildren(playersService, bgPlayers);

                    // Collect player names first for movement/teleport
                    for (uintptr_t player : bgPlayers) {
                        std::string pName = GetInstanceName(player);
                        if (!pName.empty()) newNames.push_back(pName);
                    }

                    UpdateMovement(localPlayer, localChar, workspaceObj, playersService, localPos, newNames);

                    for (uintptr_t player : bgPlayers) {
                        if (player == localPlayer) continue;
                        std::string pName = GetInstanceName(player);
                        if (pName.empty()) continue;

                        uintptr_t character = mem.Read<uintptr_t>(player + offsets::ModelInstance);
                        if (!character && workspaceObj) character = FindFirstChild(workspaceObj, pName);
                        if (!character) continue;

                        uintptr_t rootPart = FindFirstChild(character, "HumanoidRootPart");
                        if (!rootPart) continue;
                        uintptr_t prim = mem.Read<uintptr_t>(rootPart + offsets::Primitive);
                        if (!prim) continue;
                        Vector3 rPos = mem.Read<Vector3>(prim + offsets::Position);

                        uintptr_t humanoid = FindFirstChild(character, "Humanoid");
                        float hp = 100.0f, maxHp = 100.0f;
                        if (humanoid) {
                            hp = mem.Read<float>(humanoid + offsets::Health);
                            maxHp = mem.Read<float>(humanoid + offsets::MaxHealth);
                        }

                        Vector3 hPos = {0,0,0};
                        bool hasH = false;
                        uintptr_t realHead = FindFirstChild(character, "Head");
                        if (realHead) {
                            uintptr_t hPrim = mem.Read<uintptr_t>(realHead + offsets::Primitive);
                            if (hPrim) {
                                hPos = mem.Read<Vector3>(hPrim + offsets::Position);
                                hasH = true;
                            }
                        }

                        PlayerEntity pe;
                        pe.name = pName;
                        pe.rootPos = rPos;
                        pe.headPos = hPos;
                        pe.health = hp;
                        pe.maxHealth = maxHp;
                        pe.hasHead = hasH;
                        newEntities.push_back(std::move(pe));
                    }
                }

                GameSnapshot snap;
                snap.entities = std::move(newEntities);
                snap.localPos = localPos;
                snap.viewMatrix = viewMatrix;
                snap.playerNames = std::move(newNames);
                snap.isLoaded = isGameLoaded;
                GameState::Get().Update(std::move(snap));
            }
            else {
                GameSnapshot emptySnap;
                emptySnap.isLoaded = false;
                GameState::Get().Update(std::move(emptySnap));
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
}

int main() {
    if (!GetConsoleWindow()) AllocConsole();

    FILE* fp;
    freopen_s(&fp, "CONOUT$", "w", stdout);
    HWND consoleWnd = GetConsoleWindow();

    HMENU hMenu = GetSystemMenu(consoleWnd, FALSE);
    if (hMenu) EnableMenuItem(hMenu, SC_CLOSE, MF_BYCOMMAND | MF_DISABLED | MF_GRAYED);

    ShowWindow(consoleWnd, SW_SHOW);
    SetForegroundWindow(consoleWnd);
    std::cout << "[!] Press 'END' to hide/show this console window. Launch roblox for start." << std::endl;

    std::thread aspectThread(AspectRatioThread);
    aspectThread.detach();

    std::thread bgWorker(BackgroundWorker);
    bgWorker.detach();

    if (!g_Overlay.InitializeWindow()) return -1;
    if (!g_Overlay.InitializeD3D()) return -1;

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;

    UI::LoadFonts(io);
    UI::SetupStyle();

    ImGui_ImplWin32_Init(g_Overlay.hwnd);
    ImGui_ImplDX11_Init(g_Overlay.pd3dDevice, g_Overlay.pd3dDeviceContext);

    bool done = false;
    bool menuOpen = false;
    bool consoleVisible = true;

    hKeyboardHook = SetWindowsHookEx(WH_KEYBOARD_LL, LowLevelKeyboardProc, NULL, 0);

    while (!done) {
        MSG msg;
        while (PeekMessage(&msg, NULL, 0U, 0U, PM_REMOVE)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
            if (msg.message == WM_QUIT) done = true;
        }
        if (done) break;

        if (toggleMenuFlag) {
            toggleMenuFlag = false;
            menuOpen = !menuOpen;
        }

        showMenu = menuOpen;
        UI::SetMenuVisible(menuOpen);
        UI::UpdateAnimations(ImGui::GetIO().DeltaTime);

        if (toggleConsoleFlag) {
            toggleConsoleFlag = false;
            consoleVisible = !consoleVisible;
            if (consoleVisible) {
                ShowWindow(consoleWnd, SW_RESTORE);
                ShowWindow(consoleWnd, SW_SHOW);
                SetForegroundWindow(consoleWnd);
            }
            else {
                ShowWindow(consoleWnd, SW_HIDE);
            }
        }

        static bool lastMenuOpen = false;
        if (menuOpen != lastMenuOpen) {
            LONG exStyle = GetWindowLong(g_Overlay.hwnd, GWL_EXSTYLE);
            if (menuOpen) {
                exStyle &= ~WS_EX_TRANSPARENT;
                SetWindowLong(g_Overlay.hwnd, GWL_EXSTYLE, exStyle);
                
                // Force overlay to front and activate it
                SetWindowPos(g_Overlay.hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW);
                SetActiveWindow(g_Overlay.hwnd);
                SetForegroundWindow(g_Overlay.hwnd);
            }
            else {
                exStyle |= WS_EX_TRANSPARENT;
                SetWindowLong(g_Overlay.hwnd, GWL_EXSTYLE, exStyle);
                HWND robloxFocus = FindWindowW(NULL, OBF_WSTR(L"Roblox"));
                if (robloxFocus) SetForegroundWindow(robloxFocus);
            }
            lastMenuOpen = menuOpen;
        }

        // Process keybinds for hotkey toggling
        UI::ProcessKeybinds();

        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

        ImDrawList* drawList = ImGui::GetBackgroundDrawList();

        HWND robloxWindow = FindWindowW(NULL, OBF_WSTR(L"Roblox"));
        HWND activeWindow = GetForegroundWindow();
        bool robloxVisible = robloxWindow && !IsIconic(robloxWindow) && (activeWindow == robloxWindow || activeWindow == g_Overlay.hwnd);

        if (robloxWindow) {
            RECT rect;
            if (GetWindowRect(robloxWindow, &rect)) {
                int width = rect.right - rect.left;
                int height = rect.bottom - rect.top;
                int x = rect.left;
                int y = rect.top;

                if (g_Overlay.screenWidth != width || g_Overlay.screenHeight != height) {
                    g_Overlay.screenWidth = width;
                    g_Overlay.screenHeight = height;
                    SetWindowPos(g_Overlay.hwnd, HWND_TOPMOST, x, y, width, height, SWP_NOREDRAW);
                }
            }
        }

        ImVec2 radarCenter;
        float radarRadius = 0.0f;
        ImDrawList* radarDrawList = nullptr;

        RenderRadar(radarDrawList, radarCenter, radarRadius, menuOpen, robloxVisible);

        if (robloxWindow) {
            if (!mem.IsAttached()) {
                if (mem.Attach(OBF_WSTR(L"RobloxPlayerBeta.exe"))) {
                    std::string liveVersion = GetLatestRobloxVersionHash();
                    if (!liveVersion.empty() && liveVersion.find("version-") != std::string::npos) {
                        std::cout << "[INFO] Live Roblox version from API: " << liveVersion << std::endl;
                        FetchOffsets(liveVersion);
                        std::cout << std::endl;
                        std::cout << "[!] If ESP is not working, make sure you are on the latest Roblox version." << std::endl;
                        std::cout << "    Download link: https://rdd.weao.gg/?channel=LIVE&binaryType=WindowsPlayer&version=" << liveVersion << "&includeLauncher=true&parallelDownloads=false" << std::endl;
                        std::cout << std::endl;
                    }
                    else {
                        std::cout << "[WARN] Could not fetch version from API, fetching latest offsets..." << std::endl;
                        FetchOffsets("");
                    }
                }
            }

            if (mem.IsAttached() && mem.BaseAddress != 0) {
                GameSnapshot snapshot = GameState::Get().GetSnapshot();

                if (!snapshot.isLoaded) {
                    if (robloxVisible)
                        drawList->AddText(ImVec2(20, 20), ImColor(0, 255, 255), "Roblox is open. Waiting for Place to Load...");
                }
                else {
                    AimbotContext aimCtx;
                    aimCtx.screenCenterX = g_Overlay.screenWidth / 2.0f;
                    aimCtx.screenCenterY = g_Overlay.screenHeight / 2.0f;

                    if (cfg::esp_enabled && robloxVisible) {
                        RenderRadarViewCone(radarDrawList, radarCenter, radarRadius, snapshot.viewMatrix);

                        if (cfg::aim_enabled && cfg::aim_draw_fov) {
                            drawList->AddCircle(ImVec2(aimCtx.screenCenterX, aimCtx.screenCenterY), cfg::aim_fov, ImColor(255, 255, 255, 100), 64, 1.0f);
                        }

                        for (const auto& cached : snapshot.entities) {
                            RenderEntityESP(drawList, cached, snapshot.localPos, snapshot.viewMatrix, g_Overlay.screenWidth, g_Overlay.screenHeight);
                            RenderRadarEntity(radarDrawList, radarCenter, radarRadius, cached.rootPos, snapshot.localPos, cached.name);

                            if (cached.hasHead) {
                                ProcessAimbotTarget(cached.name, cached.headPos, snapshot.localPos, snapshot.viewMatrix, g_Overlay.screenWidth, g_Overlay.screenHeight, aimCtx);
                            }
                        }
                    }

                    ApplyAimbot(aimCtx);
                }
            }
            else {
                if (robloxVisible)
                    drawList->AddText(ImVec2(20, 20), ImColor(255, 255, 0), "Waiting for Memory access... (Run as Admin)");
            }
        }
        else {
            mem.Detach();
        }

        g_Overlay.RenderMenu(menuOpen);

        // Render keybind popup (if open)
        UI::RenderKeybindPopup();

        // Render toast notifications in bottom-right corner
        UI::RenderNotifications();

        ImGui::Render();
        const float clear_color_with_alpha[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
        g_Overlay.pd3dDeviceContext->OMSetRenderTargets(1, &g_Overlay.mainRenderTargetView, nullptr);
        g_Overlay.pd3dDeviceContext->ClearRenderTargetView(g_Overlay.mainRenderTargetView, clear_color_with_alpha);
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
        g_Overlay.pSwapChain->Present(1, 0);
    }

    mem.Detach();
    UnhookWindowsHookEx(hKeyboardHook);
    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();
    g_Overlay.Cleanup();

    if (fp) fclose(fp);
    FreeConsole();

    return 0;
}
