#ifndef SHAPESPACE_WORM_H
#define SHAPESPACE_WORM_H
#include <vector>

#include "combat/components.h"
#include "engine/ECS.h"
#include "engine/shake.h"
#include "engine/standardcomponents.h"
#include "engine/vec.h"

namespace Enemies {
    enum class WormState {
        Far,
        Wandering,
        Squeezing,
        Dying,
    };

    struct WormSegment {
        Vec2 position;
        float angle = 0.0f;
    };

    struct Worm {
        std::vector<WormSegment> segments;
        std::vector<Vec2> joints;

        float headAngle = 0.0f;
        float scale = 1.0f;
        float damageCoeff;

        TextureResource* wormBodyTex;
        TextureResource* wormFaceTex;
        TextureResource* wormPupilTex;
        TextureResource* wormPupilDeadTex;
        TextureResource* wormTailTex;

        Vec2 target = Vec2::zero();
        WormState state = WormState::Far;

        Timestamp lastStateSwitch = Timestamp::now();

        GameTimer farStateDuration = GameTimer::ofGameTime(Duration::ofSeconds(5));
        GameTimer shootTimer = GameTimer::ofGameTime(Duration::ofSeconds(5));
        GameTimer starRainTimer = GameTimer::ofGameTime(Duration::ofSeconds(0.5));
        GameTimer starRainStateDuration = GameTimer::ofGameTime(Duration::ofSeconds(15));

        GameTimer explodeTimer = GameTimer::ofGameTime(Duration::ofSeconds(5), false);
        GameTimer smallExplosionTimer = GameTimer::ofGameTime(Duration::ofSeconds(0.3), false);

        Universe::Shake pupilShake = { .trauma = 1.0f, .decayPerSecond = 0 };

        explicit Worm(
            const Vec2 startingPos,
            const std::uint32_t segmentCount,
            const float scale,
            const float damageCoeff,
            TextureResource* wormBodyTex,
            TextureResource* wormFaceTex,
            TextureResource* wormPupilTex,
            TextureResource* wormPupilDeadTex,
            TextureResource* wormTailTex
        ) : scale(scale), damageCoeff(damageCoeff), wormBodyTex(wormBodyTex), wormFaceTex(wormFaceTex), wormPupilTex(wormPupilTex), wormPupilDeadTex(wormPupilDeadTex), wormTailTex(wormTailTex) {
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

    void processWorm(const entt::view<With<Worm, Transform2d, Components::Health, Components::HurtRegions, Components::DamageSource>>&);
    void drawWorm(const entt::view<With<Worm, Transform2d>>&);

    Entity worm(Vec2 position, std::uint32_t level);
}

#endif //SHAPESPACE_WORM_H
