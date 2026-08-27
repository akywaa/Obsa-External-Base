#pragma once
#include <Windows.h>
#include <d3d11.h>

class Overlay {
public:
    HWND hwnd = NULL;
    int screenWidth = 0;
    int screenHeight = 0;

    ID3D11Device* pd3dDevice = nullptr;
    ID3D11DeviceContext* pd3dDeviceContext = nullptr;
    IDXGISwapChain* pSwapChain = nullptr;
    ID3D11RenderTargetView* mainRenderTargetView = nullptr;

    bool InitializeWindow();
    bool InitializeD3D();
    void Cleanup();
    void CreateRenderTarget();
    void CleanupRenderTarget();
    void RenderMenu(bool& menuOpen);
};

extern Overlay g_Overlay;
extern bool toggleConsoleFlag;
extern bool toggleMenuFlag;