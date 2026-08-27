#include "OffsetsSync.h"
#include "Offsets.h"
#include "../Common/InternetHandle.h"
#include <Windows.h>
#include <wininet.h>
#include <iostream>
#include <sstream>
#include <unordered_map>

std::string GetLatestRobloxVersionHash() {
    auto hInternet = MakeInternetHandle(InternetOpenA("ObsaExternal", INTERNET_OPEN_TYPE_DIRECT, NULL, NULL, 0));
    if (!hInternet) return "";

    auto hConnect = MakeInternetHandle(InternetOpenUrlA(hInternet.get(),
        "https://clientsettingscdn.roblox.com/v2/client-version/WindowsPlayer",
        NULL, 0, INTERNET_FLAG_RELOAD, 0));

    if (!hConnect) return "";

    char buffer[1024];
    DWORD bytesRead;
    std::string response;
    while (InternetReadFile(hConnect.get(), buffer, sizeof(buffer), &bytesRead) && bytesRead > 0)
        response.append(buffer, bytesRead);

    hConnect.reset();
    hInternet.reset();

    std::string searchKey = "\"clientVersionUpload\":\"";
    size_t pos = response.find(searchKey);
    if (pos != std::string::npos) {
        pos += searchKey.length();
        size_t endPos = response.find("\"", pos);
        if (endPos != std::string::npos)
            return response.substr(pos, endPos - pos);
    }
    return "";
}

bool IsVersionValid(std::string version) {
    auto hInternet = MakeInternetHandle(InternetOpenA("ObsaExternal", INTERNET_OPEN_TYPE_DIRECT, NULL, NULL, 0));
    if (!hInternet) return false;
    std::string url = "https://offsets.imtheo.lol/" + version + "/offsets.hpp";
    auto hUrl = MakeInternetHandle(InternetOpenUrlA(hInternet.get(), url.c_str(), NULL, 0, INTERNET_FLAG_RELOAD, 0));
    if (!hUrl) return false;
    return true;
}

void FetchOffsets(std::string version) {
    std::cout << "[+] Syncing configuration..." << std::endl;
    auto hInternet = MakeInternetHandle(InternetOpenA("ObsaExternal", INTERNET_OPEN_TYPE_DIRECT, NULL, NULL, 0));
    if (!hInternet) { std::cout << "[-] Failed to open internet connection." << std::endl; return; }

    std::string url = "https://offsets.imtheo.lol/";
    if (!version.empty()) {
        url += version + "/offsets.hpp";
    }
    else {
        url += "offsets.hpp";
    }

    auto hUrl = MakeInternetHandle(InternetOpenUrlA(hInternet.get(), url.c_str(), NULL, 0, INTERNET_FLAG_RELOAD, 0));
    if (!hUrl) { std::cout << "[-] Failed to connect to URL. Using default offsets." << std::endl; return; }

    std::string data;
    char buffer[1024];
    DWORD bytesRead;
    while (InternetReadFile(hUrl.get(), buffer, sizeof(buffer), &bytesRead) && bytesRead > 0) {
        data.append(buffer, bytesRead);
    }

    hUrl.reset();
    hInternet.reset();

    if (data.empty() || data.find("404 Not Found") != std::string::npos || data.find("<html") != std::string::npos) {
        std::cout << "[-] Configuration sync failed. Using defaults." << std::endl;
        return;
    }

    std::istringstream stream(data);
    std::string line;
    std::string currentNamespace = "";
    int updatedCount = 0;

    while (std::getline(stream, line)) {
        if (line.find("namespace ") != std::string::npos) {
            size_t start = line.find("namespace ") + 10;
            size_t end = line.find("{", start);
            if (end != std::string::npos) {
                currentNamespace = line.substr(start, end - start);
                currentNamespace.erase(currentNamespace.find_last_not_of(" \n\r\t") + 1);
            }
        }

        size_t valPos = line.find("= 0x");
        if (valPos != std::string::npos) {
            std::string varPart = line.substr(0, valPos);
            std::string valPart = line.substr(valPos + 2);

            size_t semi = valPart.find(";");
            if (semi != std::string::npos) valPart = valPart.substr(0, semi);
            valPart.erase(valPart.find_last_not_of(" \n\r\t") + 1);

            varPart.erase(varPart.find_last_not_of(" \t") + 1);
            size_t lastSpace = varPart.find_last_of(" \t");
            std::string varName = varPart.substr(lastSpace + 1);

            try {
                uintptr_t value = std::stoull(valPart, nullptr, 16);

                static const std::unordered_map<std::string, uintptr_t*> offsetMap = {
                    { "FakeDataModel.Pointer", &offsets::FakeDataModelPointer },
                    { "FakeDataModel.RealDataModel", &offsets::RealDataModel },
                    { "DataModel.GameLoaded", &offsets::GameLoaded },
                    { "DataModel.Workspace", &offsets::Workspace },
                    { "Workspace.CurrentCamera", &offsets::CurrentCamera },
                    { "Camera.Rotation", &offsets::CameraRotation },
                    { "VisualEngine.Pointer", &offsets::VisualEnginePointer },
                    { "VisualEngine.ViewMatrix", &offsets::ViewMatrix },
                    { "Instance.ChildrenStart", &offsets::Children },
                    { "Instance.NameContainer", &offsets::NameContainer },
                    { "Instance.Name", &offsets::Name },
                    { "Misc.StringLength", &offsets::StringLength },
                    { "Player.LocalPlayer", &offsets::LocalPlayer },
                    { "Player.ModelInstance", &offsets::ModelInstance },
                    { "Humanoid.Health", &offsets::Health },
                    { "Humanoid.MaxHealth", &offsets::MaxHealth },
                    { "Humanoid.MoveDirection", &offsets::MoveDirection },
                    { "Humanoid.Walkspeed", &offsets::Walkspeed },
                    { "Humanoid.WalkspeedCheck", &offsets::WalkspeedCheck },
                    { "Humanoid.PlatformStand", &offsets::PlatformStand },
                    { "BasePart.Primitive", &offsets::Primitive },
                    { "Primitive.Position", &offsets::Position },
                    { "Lighting.Brightness", &offsets::Lighting_Brightness },
                    { "Lighting.ClockTime", &offsets::Lighting_ClockTime },
                    { "Lighting.FogEnd", &offsets::Lighting_FogEnd },
                    { "Lighting.GlobalShadows", &offsets::Lighting_GlobalShadows },
                    { "Lighting.Ambient", &offsets::Lighting_Ambient },
                    { "Lighting.OutdoorAmbient", &offsets::Lighting_OutdoorAmbient },
                    { "Lighting.ColorShift_Top", &offsets::Lighting_ColorShift_Top },
                    { "Lighting.ColorShift_Bottom", &offsets::Lighting_ColorShift_Bottom },
                    { "Lighting.EnvironmentDiffuseScale", &offsets::Lighting_EnvironmentDiffuseScale },
                    { "Lighting.EnvironmentSpecularScale", &offsets::Lighting_EnvironmentSpecularScale },
                };

                std::string fullKey = currentNamespace + "." + varName;
                auto it = offsetMap.find(fullKey);
                if (it != offsetMap.end()) {
                    *(it->second) = value;
                    updatedCount++;
                }
            }
            catch (...) {}
        }
    }
    std::cout << "[+] Configuration synced successfully." << std::endl;
}