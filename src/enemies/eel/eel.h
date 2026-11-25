#ifndef SHAPESPACE_EEL_H
#define SHAPESPACE_EEL_H
#include "assetstore.h"
#include "combat/components.h"
#include "engine/ecslayer.h"
#include "engine/standardcomponents.h"


namespace Enemies {
    struct Eel {
        float phase = 0.0f;
        Vec2 target;
        Timestamp lastTargetPickDuringDrift;
    };

    inline Entity eel(const Vec2 position, const uint32_t health) {
        const auto tex = AssetStore::getEelTexture();

        return Universe::makeEntity(
            Transform2d(position),
            Velocity(),
            Sprite(tex).setScale(2.0f),
            RenderLayer(0),
            Components::HurtRegions{
                .layer = Combat::DamageLayer::Enemy,
                .regions = { Components::HurtRegion{ .box = Geometry::LocalBox(Vec2::square(30), Vec2::square(-15)) } }
            },
            Components::Health(health),
            BezierSpine::zeroed(),
            Eel{ .target = position, .lastTargetPickDuringDrift = Timestamp::longAgo() }
        );
    }

    using EelComponents = With<Eel, Transform2d, Velocity, Sprite, Components::Health, BezierSpine>;

    void processEel(const entt::view<EelComponents>&);
}


#endif //SHAPESPACE_EEL_H
