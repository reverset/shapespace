#ifndef SHAPESPACE_COMBAT_TYPES_H
#define SHAPESPACE_COMBAT_TYPES_H

#include <cstdint>
#include <optional>

#include "raylib.h"

#include "../engine/ecslayer.h"
#include "../engine/timer.h"
#include "engine/geometry.h"
#include "engine/particles.h"

namespace Combat {
    using Amount = std::uint32_t;

    enum class DamageKind {
        Regular,
        Critical,
    };

    enum class DamageLayer {
        Player,
        Enemy,
    };

    struct DamageEffect {
        Amount damage;
        DamageKind kind;
        DamageLayer targetLayer;

        Entity instigator;
        std::optional<Color> colorOverride;

        explicit DamageEffect(
            const uint32_t damage,
            const DamageKind kind,
            const DamageLayer targetLayer,
            const Entity instigator = entt::null,
            const std::optional<Color>& colorOverride = std::nullopt
        ) : damage(damage), kind(kind), targetLayer(targetLayer), instigator(instigator), colorOverride(colorOverride) {}

        DamageEffect& setDamage(const Amount damage) {
            this->damage = damage;
            return *this;
        }
    };

    enum class HitMode {
        OncePerTarget,
        RepeatAfterInterval,
    };

    struct HitPolicy {
        HitMode mode = HitMode::OncePerTarget;
        // Total valid hits across all targets for this damage source.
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
        bool valid = false;
        bool fatal = false;
    };
}

#endif //SHAPESPACE_COMBAT_TYPES_H
