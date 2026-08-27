#pragma once
#include <Windows.h>
#include <string>
#include <vector>
#include <atomic>

namespace cfg {
    // Visuals
    inline std::atomic<bool> esp_enabled{ true };
    inline std::atomic<bool> esp_boxes{ true };
    inline std::atomic<bool> esp_names{ true };
    inline std::atomic<bool> esp_health{ true };
    inline std::atomic<bool> esp_distance{ true };
    inline std::atomic<bool> esp_lines{ false };
    inline std::atomic<bool> esp_skeleton{ false };
    inline std::atomic<bool> esp_head{ false };
    inline float esp_head_color[3] = { 1.0f, 0.0f, 0.0f };
    inline float esp_color[3] = { 0.0f, 1.0f, 0.0f };

    // Radar
    inline std::atomic<bool> radar_enabled{ false };
    inline std::atomic<float> radar_range{ 150.0f };

    // World & Screen
    inline std::atomic<bool> aspect_ratio_enabled{ false };
    inline std::atomic<float> aspect_ratio_value{ 0.80f };
    inline std::atomic<bool> fullbright_enabled{ false };
    inline std::atomic<bool> custom_ambient_enabled{ false };
    inline float custom_ambient_color[3] = { 1.0f, 0.0f, 0.0f };

    // Movement & Exploits
    inline std::atomic<bool> walkspeed_enabled{ false };
    inline std::atomic<float> walkspeed_value{ 50.0f };
    inline std::atomic<bool> noclip_enabled{ false };
    inline std::atomic<bool> airstuck_enabled{ false };
    inline std::atomic<bool> infjump_enabled{ false };
    inline std::atomic<bool> execute_player_tp{ false };
    inline std::atomic<int> selected_player_idx{ 0 };

    // Aimbot
    inline std::atomic<bool> aim_enabled{ false };
    inline std::atomic<bool> aim_draw_fov{ true };
    inline std::atomic<float> aim_fov{ 100.0f };
    inline std::atomic<float> aim_smooth{ 5.0f };
    inline std::atomic<float> aim_sens{ 0.5f };
    inline std::atomic<int> aim_key{ VK_RBUTTON };
    inline char aim_ignore_names[256] = "deadbody, dummy, npc";
    inline char manual_version_buffer[128] = "";
}
