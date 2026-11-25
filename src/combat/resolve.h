#ifndef SHAPESPACE_RESOLVE_H
#define SHAPESPACE_RESOLVE_H

#include "components.h"
#include "types.h"
#include "engine/standardcomponents.h"

namespace Combat {
    DamageResult resolve(const DamageRequest& req);
}

namespace CombatSystems {
    bool applyFirstOverlappingHit(
        Entity sourceEntity, const Components::DamageSource& source, Vec2 sourcePosition,
        Entity targetEntity, const Components::HurtRegions& hurtRegions, Vec2 targetPosition
    );

    void checkHitAndHurtOverlap(const entt::view<With<Components::DamageSource, const Transform2d>>& sources);

    void registerAll();
}

#endif //SHAPESPACE_RESOLVE_H
