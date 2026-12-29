#include "AimAssist.hpp"
#include <cmath>
#include <limits>

std::optional<AimTarget> select_best_target(
    const std::vector<AimTarget>& targets,
    float screen_w, float screen_h,
    float fov_px) {
    if (fov_px <= 0.0f || !std::isfinite(fov_px)) return std::nullopt;
    const float cx = screen_w * 0.5f;
    const float cy = screen_h * 0.5f;

    float best_dist = fov_px;
    std::optional<AimTarget> best;

    for (const auto& t : targets) {
        if (t.is_teammate || t.health <= 0.0f) continue;
        if (!std::isfinite(t.screen_pos.x) || !std::isfinite(t.screen_pos.y)) continue;

        float dx = t.screen_pos.x - cx;
        float dy = t.screen_pos.y - cy;
        float dist = std::hypot(dx, dy);
        if (dist < best_dist) {
            best_dist = dist;
            best = t;
        }
    }
    return best;
}

AimVec2 compute_smoothed_delta(
    const AimVec2& target_screen,
    float screen_w, float screen_h,
    float smooth) {
    float s = (smooth < 1.0f || !std::isfinite(smooth)) ? 1.0f : smooth;
    float dx = (target_screen.x - screen_w * 0.5f) / s;
    float dy = (target_screen.y - screen_h * 0.5f) / s;
    if (!std::isfinite(dx) || !std::isfinite(dy)) return {0.0f, 0.0f};
    return {dx, dy};
}

AimVec3 compute_silent_aim_direction(const AimVec3& origin, const AimVec3& target_pos) {
    float dx = target_pos.x - origin.x;
    float dy = target_pos.y - origin.y;
    float dz = target_pos.z - origin.z;
    float len = std::sqrt(dx * dx + dy * dy + dz * dz);
    if (len < 1e-5f || !std::isfinite(len)) return {0.0f, 0.0f, 1.0f};
    return {dx / len, dy / len, dz / len};
}
