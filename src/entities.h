#ifndef SHAPESPACE_ENTITIES_H
#define SHAPESPACE_ENTITIES_H

#include "engine/ECS.h"
#include "engine/standardcomponents.h"
#include "engine/universe.h"
#include "engine/vec.h"

#include "assetstore.h"
#include "particlePresets.h"
#include "combat/components.h"
#include "combat/types.h"
#include "engine/geometry.h"

namespace EntityDB {
    inline Entity bullet(const Combat::DamageEffect& damage, const Vec2 position, const Vec2 velocity, const Color tint = WHITE, const Duration lifetime = Duration::ofSeconds(3)) {
        const auto res = AssetStore::getBulletTexture();

        auto emitter = Particles::Emitter{ .effect = ParticleDB::ghost(res, tint, res->getDimensions().x * 0.4f) };
        emitter.rotation = PI;

        return Universe::makeEntity(
            NamedEntity("bullet"),
            Sprite(res, tint).setScale(0.4f),
            RenderLayer(0),
            Velocity(velocity),
            Transform2d(position, velocity.toAngle()),
            Transient(lifetime),
            Components::DamageSource{
                .effect = damage,
                .volumes = {Geometry::LocalBox(Vec2::square(10), Vec2::square(-5))},
                .hitParticles = ParticleDB::bigSparks(),
            },
            Particles::Emitters{ .emitters = {
                std::move(emitter)
            } },
            Components::DestroyOnHit{}
        );
    }
}

#endif //SHAPESPACE_ENTITIES_H
