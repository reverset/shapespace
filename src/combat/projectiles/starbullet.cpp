#include "starbullet.h"

#include "assetstore.h"
#include "particlePresets.h"
#include "combat/components.h"
#include "engine/standardcomponents.h"
#include "engine/universe.h"

namespace EntityDB {
    Entity starbullet(const Combat::DamageEffect& damage, const Vec2 pos, const Vec2 vel, const Color tint) {
        const auto res = AssetStore::getStarTexture();

        auto emitter = Particles::Emitter{ .effect = ParticleDB::starSparks() };
        emitter.rotation = PI;

        return Universe::makeEntity(
            NamedEntity("starbullet"),
            Sprite(res, tint).setScale(0.7),
            RenderLayer(10),
            Velocity(vel),
            Transform2d(pos),
            Components::DamageSource{
                .effect = damage,
                .volumes = { Geometry::LocalBox::offByHalf(Vec2::square(5)) },
                .hitParticles = ParticleDB::ring(),
            },
            Components::DestroyOnHit{},
            Particles::Emitters{ .emitters = {
                std::move(emitter)
            } },
            Transient(Duration::ofSeconds(5))
        );
    }
}
