#ifndef SHAPESPACE_EEL_H
#define SHAPESPACE_EEL_H

#include "combat/components.h"
#include "engine/ecslayer.h"
#include "engine/standardcomponents.h"


namespace Enemies {

    enum class EelState {
        Stalking,
        Lunging,
    };

    struct Eel {
        float phase = 0.0f;
        Vec2 target;
        Timestamp lastTargetPick = Timestamp::longAgo();
        Timestamp lastStateSwitch = Timestamp::now();
        EelState state = EelState::Stalking;
        Duration untilNextLunge;
    };

    Entity eel(Vec2 position, uint32_t health);

    using EelComponents = With<Eel, Transform2d, Velocity, Sprite, Components::Health, BezierSpine, Components::HurtRegions, Components::DamageSource>;

    void processEel(const entt::view<EelComponents>&);
}


#endif //SHAPESPACE_EEL_H
