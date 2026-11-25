#ifndef SHAPESPACE_WORM_H
#define SHAPESPACE_WORM_H
#include <vector>

#include "combat/components.h"
#include "engine/ecslayer.h"
#include "engine/standardcomponents.h"
#include "engine/vec.h"

namespace Enemies {
    struct WormSegment {
        Vec2 position;
        float angle = 0.0f;
    };

    struct Worm {
        std::vector<WormSegment> segments;
        std::vector<Vec2> joints;
        float headAngle = 0.0f;

        float scale = 1.0f;

        TextureResource* wormBodyTex;
        TextureResource* wormFaceTex;
        TextureResource* wormPupilTex;

        Vec2 target = Vec2::zero();

        explicit Worm(
            const Vec2 startingPos,
            const std::uint32_t segmentCount,
            const float scale,
            TextureResource* wormBodyTex,
            TextureResource* wormFaceTex,
            TextureResource* wormPupilTex
        ) : scale(scale), wormBodyTex(wormBodyTex), wormFaceTex(wormFaceTex), wormPupilTex(wormPupilTex) {
            for (std::uint32_t i = 0; i < segmentCount; i++) {
                segments.push_back(WormSegment{
                    .position = startingPos - Vec2((i+1) * 30, 0)
                });
            }

            for (std::uint32_t i = 0; i < segmentCount + 1; i++) {
                joints.push_back(startingPos - Vec2((i+1) * 30, 0));
            }
        }
    };

    void processWorm(const entt::view<With<Worm, Transform2d, Components::Health, Components::HurtRegions>>&);
    void drawWorm(const entt::view<With<Worm, Transform2d>>&);

    Entity worm(Vec2 position, std::uint32_t health);
}

#endif //SHAPESPACE_WORM_H
