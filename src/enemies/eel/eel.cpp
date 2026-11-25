#include "eel.h"

#include "enemies/enemyUtils.h"

namespace Enemies {
    constexpr float SPEED = 200.0f;
    constexpr float ACCEL = 2.0f;
    constexpr float TURN_SPEED = 4.0f;

    constexpr Duration NEXT_TARGET = Duration::ofSeconds(1.0f);

    void processEel(const entt::view<EelComponents>& view) {
        auto [player, pview] = getPlayer<const Transform2d>();

        if (player == entt::null) {
            return;
        }

        const auto playerPos = pview.get<const Transform2d>(player).position;

        for (auto [entity, eel, trans, vel, sprite, health, spine] : view.each()) {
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

            spine = BezierSpine{
                .start = Vec2(-64.0f, 10.0f * std::sin(eel.phase - 1.0f)),      // tail
                .control1 = Vec2(-42.0f, 7.0f * std::sin(eel.phase)),           // body
                .control2 = Vec2(-20.0f, 0.0f),                                 // head tangent
                .end = Vec2(0.0f, 0.0f),                                        // head
                .halfWidth = 8.0f
            };

            trans.rotation = GameUtil::moveTowardsAngle(trans.rotation, angle, Universe::getScaledDeltaTime() * TURN_SPEED);
            sprite.flipped_v = trans.rotation > PI/2.0f || trans.rotation < -PI/2.0f;
        }
    }
}
