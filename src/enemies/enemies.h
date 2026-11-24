#ifndef SHAPESPACE_ENEMIES_H
#define SHAPESPACE_ENEMIES_H

#include "basicEnemy/BasicEnemy.h"
#include "engine/universe.h"

namespace Enemies {
    void registerAll() {
        Universe::onUpdate
            .registerSystem<const BasicEnemy, const Transform2d, Velocity, Components::Health>(processBasicEnemy);
    }
}

#endif //SHAPESPACE_ENEMIES_H
