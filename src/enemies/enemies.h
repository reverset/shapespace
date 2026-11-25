#ifndef SHAPESPACE_ENEMIES_H
#define SHAPESPACE_ENEMIES_H

#include "basicEnemy/BasicEnemy.h"
#include "eel/eel.h"
#include "engine/universe.h"

namespace Enemies {
    inline void registerAll() {
        Universe::onUpdate
            .registerSystem<BasicEnemy, const Transform2d, Velocity, Components::Health>(processBasicEnemy)
            .registerSystem<Eel, Transform2d, Velocity, Sprite, Components::Health, BezierSpine, Components::HurtRegions, Components::DamageSource>(processEel);
    }
}

#endif //SHAPESPACE_ENEMIES_H
