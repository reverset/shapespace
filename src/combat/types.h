#ifndef SHAPESPACE_COMBAT_TYPES_H
#define SHAPESPACE_COMBAT_TYPES_H

#include <cstdint>
#include <optional>

#include "raylib.h"
#include "engine/ecslayer.h"

// Shared combat data. Keep this header independent of components and systems.
namespace Damage {
    enum DamageKind {
        DAMAGE_REGULAR,
        DAMAGE_CRITICAL,
    };

    struct AttackInfo {
        uint32_t damage;
        DamageKind kind;
        Entity attacker;

        std::optional<Color> colorOverride;

        explicit AttackInfo(
            const uint32_t damage,
            const DamageKind kind,
            const Entity attacker,
            const std::optional<Color> colorOverride = std::nullopt
        ) : damage(damage), kind(kind), attacker(attacker), colorOverride(colorOverride) {}
    };

    struct DamageInfo {
        AttackInfo info;
        Entity victim;
    };
}

#endif //SHAPESPACE_COMBAT_TYPES_H
