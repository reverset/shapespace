#ifndef SHAPESPACE_STATS_H
#define SHAPESPACE_STATS_H

#include "components.h"
#include "engine/universe.h"

namespace Combat {
    struct CombatStats {
        float damageMult = 1.0f;
        float damageTakenMult = 1.0f;
        float regenPerSec = 0.0f;
        float dotFraction = 0.0f;    // TODO IMPLEMENTATION

        bool powerMode = false;

        GameTimer healTimer = GameTimer::ofGameTime(Duration::ofSeconds(1));
    };
}

namespace CombatSystems {
    void processCombatStats(const entt::view<With<Combat::CombatStats, Components::Health>>&);
}

#endif //SHAPESPACE_STATS_H
