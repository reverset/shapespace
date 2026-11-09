#ifndef SHAPESPACE_COMBAT_TYPES_H
#define SHAPESPACE_COMBAT_TYPES_H

#include <cstdint>
#include <optional>

#include "raylib.h"

#include "../engine/ecslayer.h"
#include "../engine/timer.h"
#include "engine/geometry.h"

namespace Combat {
    using Amount = std::uint32_t;

    enum class DamageKind {
        Regular,
        Critical,
    };

    struct DamageEffect {
        Amount damage;
        DamageKind kind;

        std::optional<Color> colorOverride;

        explicit DamageEffect(
            const uint32_t damage,
            const DamageKind kind,
            const std::optional<Color>& colorOverride = std::nullopt
        ) : damage(damage), kind(kind), colorOverride(colorOverride) {}
    };

    enum class HitMode {
        OncePerTarget,
        RepeatAfterInterval,
    };

    struct HitPolicy {
        HitMode mode = HitMode::OncePerTarget;
        std::optional<std::uint32_t> maxHits;
        Duration interval = Duration::zero();
    };

    struct DamageRequest {
        Entity source;
        Entity instigator;
        Entity target;
        DamageEffect info;

        std::optional<std::size_t> hitRegion;
    };

    struct DamageResult {
        DamageRequest request;
        bool dealt = false;
        bool fatal = false;
    };
}

#endif //SHAPESPACE_COMBAT_TYPES_H
