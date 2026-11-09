#ifndef SHAPESPACE_RESOLVE_H
#define SHAPESPACE_RESOLVE_H

#include "components.h"
#include "types.h"

namespace Combat {
    DamageResult resolve(const DamageEffect& effect) {

    }
}

namespace CombatSystems {
    inline void checkHitAndHurtOverlap(entt::view<With<const Components::DamageSource>> sources) {
        const auto hurtables = ECSLayer::registry.view<Components::Health, const Components::HurtRegions>();

        for (auto [sourceEntity, source] : sources.each()) {
            for (auto [victimEntity, health, regions] : hurtables.each()) {

            }
        }
    }

    inline void registerAll() {

    }
}

#endif //SHAPESPACE_RESOLVE_H
