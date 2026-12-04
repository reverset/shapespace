#ifndef SHAPESPACE_BASICENEMY_H
#define SHAPESPACE_BASICENEMY_H

#include "particlePresets.h"
#include "../../assetstore.h"
#include "../../engine/ECS.h"
#include "../../engine/vec.h"
#include "../../engine/universe.h"
#include "../../engine/standardcomponents.h"
#include "../../combat/components.h"
#include "enemies/enemyMarker.h"

namespace Enemies {
    struct BasicEnemy {
        Timestamp lastFired;
        Duration shootCooldown;
        float damageCoeff;
    };

    inline Entity basicEnemy(const Vec2 position, const uint32_t level) {
        const auto tex = AssetStore::getBlankTexture();

        const std::uint64_t xpReward = RandomGen::randomNormalized() > 0.9 ? 1 : 0;

        return Universe::makeEntity(
            NamedEntity("Square Enemy"),
            Transform2d(position),
            Velocity(),
            Sprite(tex, RED)
                .setScale(1.25f)
                .setShader(AssetStore::getSquareEnemyShader()),
            AutoShaderGameTimeUpdate(),
            RenderLayer(0),
            Components::HurtRegions{
                .layer = Combat::DamageLayer::Enemy,
                .regions = { Components::HurtRegion{ .box = Geometry::LocalBox(Vec2::square(20), Vec2::square(-10)) } }
            },
            Components::Health(20 * std::pow(level, 1.2)),
            Components::PostMortem{ .destroy = true, .experienceAward = xpReward, .onDeath = [](const Entity e) {
                const auto& trans = ECS::registry.get<const Transform2d>(e);

                Particles::play(ParticleDB::pop(32), trans.position, { .tint = RED });
            } },
            BasicEnemy{ .lastFired = Timestamp::now(), .shootCooldown = Duration::ofSeconds(2), .damageCoeff = static_cast<float>(std::pow(level, 1.1)) },

            Components::DamageSound{ .sound = AssetStore::getHitSound() },
            EnemyMarker{}
        );
    }

    using BasicEnemyComponents = With<BasicEnemy, const Transform2d, Velocity, Components::Health>;

    void processBasicEnemy(const entt::view<BasicEnemyComponents>&);
}



#endif //SHAPESPACE_BASICENEMY_H
