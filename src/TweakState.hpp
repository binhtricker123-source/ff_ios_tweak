#pragma once
#include <atomic>

struct TweakState {
    std::atomic<bool> esp_enabled{true};
    std::atomic<bool> aim_enabled{false};
    std::atomic<bool> silent_aim_enabled{false};
    std::atomic<bool> no_recoil_enabled{false};
    std::atomic<float> aim_fov_px{120.0f};
    std::atomic<float> aim_smooth{4.0f};
    std::atomic<float> camera_fov{75.0f};
};

inline TweakState g_tweak_state;
