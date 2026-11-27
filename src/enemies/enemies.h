#ifndef SHAPESPACE_ENEMIES_H
#define SHAPESPACE_ENEMIES_H

#include "basicEnemy/BasicEnemy.h"
#include "eel/eel.h"
#include "engine/universe.h"
#include "worm/worm.h"

namespace Enemies {
    std::optional<std::tuple<Entity, Vec2>> findClosestEnemy(Vec2 pos);

    inline void registerAll() {
        Universe::onUpdate
            .registerSystem<BasicEnemy, const Transform2d, Velocity, Components::Health>(processBasicEnemy)
            .registerSystem<Eel, Transform2d, Velocity, Sprite, Components::Health, BezierSpine, Components::HurtRegions, Components::DamageSource>(processEel)
            .registerSystem<Worm, Transform2d, Components::Health, Components::HurtRegions, Components::DamageSource>(processWorm);

        Universe::onRender2d
            .registerSystem<Worm, Transform2d>(drawWorm);
    }
}

#endif //SHAPESPACE_ENEMIES_H
