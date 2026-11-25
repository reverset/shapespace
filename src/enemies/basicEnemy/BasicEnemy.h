#ifndef SHAPESPACE_BASICENEMY_H
#define SHAPESPACE_BASICENEMY_H

#include "../../assetstore.h"
#include "../../engine/ecslayer.h"
#include "../../engine/vec.h"
#include "../../engine/universe.h"
#include "../../engine/standardcomponents.h"
#include "../../combat/components.h"

namespace Enemies {
    struct BasicEnemy {
        Timestamp lastFired;
        Duration shootCooldown;
    };

    inline Entity basicEnemy(const Vec2 position, const uint32_t health) {
        const auto tex = AssetStore::getBlankTexture(); // TODO

        return Universe::makeEntity(
            Transform2d(position),
            Velocity(),
            Sprite(tex).setTint(RED),
            RenderLayer(0),
            Components::HurtRegions{
                .layer = Combat::DamageLayer::Enemy,
                .regions = { Components::HurtRegion{ .box = Geometry::LocalBox(Vec2::square(20), Vec2::square(-10)) } }
            },
            Components::Health(health),
            BasicEnemy{ .lastFired = Timestamp::now(), .shootCooldown = Duration::ofSeconds(2) }
        );
    }

    using BasicEnemyComponents = With<BasicEnemy, const Transform2d, Velocity, Components::Health>;

    void processBasicEnemy(const entt::view<BasicEnemyComponents>&);
}



#endif //SHAPESPACE_BASICENEMY_H
