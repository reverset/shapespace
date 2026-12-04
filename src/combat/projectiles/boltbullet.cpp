#include "boltbullet.h"

#include "assetstore.h"
#include "particlePresets.h"
#include "combat/components.h"
#include "engine/standardcomponents.h"

namespace EntityDB {
    Entity boltbullet(const Combat::DamageEffect& damage, const Vec2 pos, const Vec2 vel, const Color tint) {
        const auto res = AssetStore::getBolt1();

        auto emitter = Particles::Emitter{ .effect = ParticleDB::thruster() };
        emitter.rotation = PI;

        return Universe::makeEntity(
            NamedEntity("boltbullet"),
            Sprite(res, tint).setScale(1.5),
            RenderLayer(10),
            Velocity(vel),
            Transform2d(pos, vel.toAngle() - PI/2),
            Components::DamageSource{
                .effect = damage,
                .volumes = { Geometry::LocalBox::offByHalf(Vec2::square(20)) },
                .hitParticles = ParticleDB::bigSparks(),
            },
            Components::DestroyOnHit{},
            Particles::Emitters{ .emitters = {
                std::move(emitter)
            } },
            Transient(Duration::ofSeconds(5))
        );
    }
}
