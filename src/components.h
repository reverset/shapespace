#ifndef SHAPESPACE_COMPONENTS_H
#define SHAPESPACE_COMPONENTS_H

#include <cstdint>

#include "damage.h"
#include "engine/vec.h"

namespace Components {
    struct Health {
        uint32_t health;
        uint32_t maxHealth;

        explicit Health(const uint32_t maxHealth) : health(maxHealth), maxHealth(maxHealth) {}
    };

    struct DamageVolume {
        Vec2 dimensions;
        Damage::AttackInfo attackInfo;

        explicit DamageVolume(
            const Vec2 dimensions,
            const Damage::AttackInfo& attackInfo
        ) : dimensions(dimensions), attackInfo(attackInfo) {}
    };
}

#endif //SHAPESPACE_COMPONENTS_H
