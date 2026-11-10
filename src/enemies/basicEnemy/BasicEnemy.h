#ifndef SHAPESPACE_BASICENEMY_H
#define SHAPESPACE_BASICENEMY_H

#include "../../assetstore.h"
#include "../../engine/ecslayer.h"
#include "../../engine/vec.h"
#include "../../engine/universe.h"
#include "../../engine/standardcomponents.h"
#include "../../combat/components.h"

namespace Enemies {
    struct BasicEnemy {};

    inline Entity basicEnemy(const Vec2 position, const uint32_t health) {
        const auto tex = AssetStore::getBlankTexture(); // TODO

        return Universe::makeEntity(
            Transform2d(position),
            Sprite(tex).setTint(RED),
            RenderLayer(0),
            Components::HurtRegions{
                .regions = { Components::HurtRegion{ .box = Geometry::LocalBox(Vec2::square(10)) } }
            },
            Components::Health(health),
            BasicEnemy{}
        );
    }
}



#endif //SHAPESPACE_BASICENEMY_H
