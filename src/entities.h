#ifndef SHAPESPACE_ENTITIES_H
#define SHAPESPACE_ENTITIES_H

#include "engine/ecslayer.h"
#include "engine/standardcomponents.h"
#include "engine/universe.h"
#include "engine/vec.h"

namespace EntityDB {
    inline Entity bullet(const Vec2 position, const Vec2 velocity, const Duration lifetime = Duration::ofSeconds(3)) {
        const auto res = AssetStore::getBlankTexture(); // TODO

        return Universe::makeEntity(
            Sprite(res),
            RenderLayer(0),
            Velocity(velocity),
            Transform2d(position),
            Transient(lifetime)
        );
    }
}

#endif //SHAPESPACE_ENTITIES_H
