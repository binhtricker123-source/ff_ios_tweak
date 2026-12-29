#pragma once
#include <cstdint>
#include <optional>

struct OffsetsConfig {
    // Measured from supplied UnityFramework + global-metadata.dat (v31)
    static constexpr uint64_t CODE_REGISTRATION_RVA = 0xb0f7dd8;
    static constexpr uint64_t METADATA_REGISTRATION_RVA = 0xb272bf8;

    // Runtime-resolved or build-specific offsets (std::nullopt = unset)
    std::optional<uint64_t> camera_main_va;
    std::optional<uint64_t> world_to_camera_offset;
    std::optional<uint64_t> projection_matrix_offset;
    std::optional<uint64_t> entity_list_va;
    std::optional<uint64_t> player_pos_offset;
    std::optional<uint64_t> player_health_offset;
    std::optional<uint64_t> player_team_offset;

    bool is_esp_ready() const {
        return camera_main_va && entity_list_va && player_pos_offset && player_health_offset;
    }
};
