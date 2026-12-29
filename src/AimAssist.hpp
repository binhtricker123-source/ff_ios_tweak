#pragma once
#include <optional>
#include <vector>

struct AimVec2 { float x, y; };
struct AimVec3 { float x, y, z; };

struct AimTarget {
    AimVec3 world_pos;
    AimVec2 screen_pos;
    float health;
    bool is_teammate;
};

// Selects closest valid target to screen center within fov_px
std::optional<AimTarget> select_best_target(
    const std::vector<AimTarget>& targets,
    float screen_w, float screen_h,
    float fov_px);

// Computes smoothed delta toward target screen position (smooth >= 1.0f)
AimVec2 compute_smoothed_delta(
    const AimVec2& target_screen,
    float screen_w, float screen_h,
    float smooth);

// Computes normalized 3D direction from origin (camera/muzzle) to target world_pos for Silent Aim
AimVec3 compute_silent_aim_direction(const AimVec3& origin, const AimVec3& target_pos);
