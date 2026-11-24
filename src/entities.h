#ifndef SHAPESPACE_ENTITIES_H
#define SHAPESPACE_ENTITIES_H

#include "engine/ecslayer.h"
#include "engine/standardcomponents.h"
#include "engine/universe.h"
#include "engine/vec.h"

#include "assetstore.h"
#include "combat/components.h"
#include "combat/types.h"
#include "engine/geometry.h"

namespace EntityDB {
    inline Entity bullet(const Combat::DamageEffect& damage, const Vec2 position, const Vec2 velocity, Color tint = WHITE, const Duration lifetime = Duration::ofSeconds(3)) {
        const auto res = AssetStore::getBulletTexture();

        return Universe::makeEntity(
            Sprite(res, tint),
            RenderLayer(0),
            Velocity(velocity),
            Transform2d(position, velocity.toAngle()),
            Transient(lifetime),
            Components::DamageSource{
                damage,
                {Geometry::LocalBox(Vec2::square(10), Vec2::square(-5))}
            },
            Components::DestroyOnHit{}
        );
    }
}

#endif //SHAPESPACE_ENTITIES_H
