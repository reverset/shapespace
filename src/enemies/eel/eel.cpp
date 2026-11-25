#include "eel.h"

#include "enemies/enemyUtils.h"

namespace Enemies {
    constexpr float SPEED = 200.0f;
    constexpr float ACCEL = 2.0f;
    constexpr float TURN_SPEED = 4.0f;

    constexpr Duration NEXT_TARGET = Duration::ofSeconds(1.0f);

    namespace { // TODO: this may be unnecessary since the eel always faces the player
        struct BodySample {
            float t; // position along the bezier curve
            float halfWidth; // distance from center of rectangle to the side.
        };

        // samples of each segment of the body,
        constexpr BodySample bodySamples[] = {
            {0.03f, 2.5f}, {0.09f, 3.0f}, {0.18f, 4.0f}, {0.30f, 4.75f},
            {0.44f, 5.25f}, {0.58f, 5.5f}, {0.74f, 6.5f}, {0.88f, 6.5f}
        };

        BezierSpine eelSpine(const float phase) {
            return {
                .start = Vec2(-64.0f, 10.0f * std::sin(phase - 1.0f)),
                .control1 = Vec2(-42.0f, 7.0f * std::sin(phase)),
                .control2 = Vec2(-20.0f, 0.0f),
                .end = Vec2::zero(),
                .halfWidth = 8.0f
            };
        }

        void updateHurtboxes(Components::HurtRegions& hurt, const BezierSpine& spine, const Transform2d& trans, const Sprite& sprite) {
            const float scale = trans.scale * sprite.scale;

            for (std::size_t i = 0; i < std::size(bodySamples); ++i) {
                const auto [t, halfWidth] = bodySamples[i];
                const Vec2 point = GetSplinePointBezierCubic(spine.start, spine.control1, spine.control2, spine.end, t);
                const Vec2 center = (point * scale).rotate(trans.rotation);
                const Vec2 halfSize = Vec2::square(halfWidth * std::abs(scale));
                hurt.regions[i].box = Geometry::LocalBox(halfSize * 2.0f, center - halfSize);
            }
        }
    }

    Entity eel(const Vec2 position, const uint32_t health) {
        const Transform2d trans(position);
        Sprite sprite(AssetStore::getEelTexture());
        sprite.setScale(2.0f);

        Eel eelState{ .target = position, .lastTargetPickDuringDrift = Timestamp::longAgo() };

        const auto spine = eelSpine(eelState.phase);

        Components::HurtRegions hurt{ .layer = Combat::DamageLayer::Enemy };

        hurt.regions.resize(std::size(bodySamples), { .box = Geometry::LocalBox(Vec2::zero()) });
        updateHurtboxes(hurt, spine, trans, sprite);

        return Universe::makeEntity(
            trans,
            Velocity(),
            sprite,
            RenderLayer(0),
            std::move(hurt),
            Components::Health(health), spine, eelState,
            Components::PostMortem{ .destroy = true }
        );
    }

    void processEel(const entt::view<EelComponents>& view) {
        auto [player, pview] = getPlayer<const Transform2d>();

        if (player == entt::null) {
            return;
        }

        const auto playerPos = pview.get<const Transform2d>(player).position;

        for (auto [entity, eel, trans, vel, sprite, health, spine, hurt] : view.each()) {
            if (health.isDead()) continue;

            const auto direction = trans.position.directionTo(playerPos);
            const auto angle = direction.toAngle();

            const auto directionToTarget = trans.position.directionTo(eel.target, SPEED);

            if (eel.lastTargetPickDuringDrift.hasElapsed(NEXT_TARGET)) {
                eel.lastTargetPickDuringDrift = Timestamp::now();

                eel.target = playerPos + Vec2::randomDirection(100.0f);
            }
            vel.velocity = vel.velocity.lerp(directionToTarget, Universe::getScaledDeltaTime() * ACCEL);

            const float mag = (vel.velocity.magnitude() - 50.0f) / 100.0f;
            const float phaseSpeed = GameUtil::clamp(12.0f * mag, 6.0f, 12.0f);
            eel.phase += phaseSpeed * Universe::getScaledDeltaTime();

            spine = eelSpine(eel.phase);

            trans.rotation = GameUtil::moveTowardsAngle(trans.rotation, angle, Universe::getScaledDeltaTime() * TURN_SPEED);
            sprite.flipped_v = trans.rotation > PI/2.0f || trans.rotation < -PI/2.0f;
            updateHurtboxes(hurt, spine, trans, sprite);
        }
    }
}
