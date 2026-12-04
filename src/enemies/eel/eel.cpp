#include "eel.h"

#include "enemies/enemies.h"
#include "enemies/enemyUtils.h"
#include "engine/standardcomponents.h"

namespace Enemies {

    namespace {
        constexpr float SPEED = 200.0f;
        constexpr float ACCEL = 2.0f;
        constexpr float TURN_SPEED = 4.0f;
        constexpr float LUNGE_SPEED = 500.0f;

        constexpr float DISTANCE_FROM_PLAYER = 120.0f;

        constexpr Combat::Amount BASE_MELEE_DAMAGE = 20;

        constexpr Duration NEXT_TARGET = Duration::ofSeconds(1.0f);
        constexpr Duration STATE_SWITCH = Duration::ofSeconds(5.0f);
        constexpr Duration LUNGE_DURATION = Duration::ofSeconds(1.0f);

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

        void updateHurtboxes(
            Components::HurtRegions& hurt,
            const BezierSpine& spine,
            const Transform2d& trans,
            const Sprite& sprite
        ) {
            const float scale = trans.scale * sprite.scale;

            for (std::size_t i = 0; i < std::size(bodySamples); ++i) {
                const auto [t, halfWidth] = bodySamples[i];
                const Vec2 point = GetSplinePointBezierCubic(spine.start, spine.control1, spine.control2, spine.end, t);
                const Vec2 center = (point * scale).rotate(trans.rotation);
                const Vec2 halfSize = Vec2::square(halfWidth * std::abs(scale));
                hurt.regions[i].box = Geometry::LocalBox(halfSize * 2.0f, center - halfSize);
            }
        }

        Geometry::LocalBox getHeadBox(const Components::HurtRegions& regions) {
            return regions.regions.at(regions.regions.size() - 1).box;
        }

        void updateHitBox(Components::DamageSource& dmgSource, const Components::HurtRegions& hurt) {
           dmgSource.volumes.at(0) = getHeadBox(hurt);
        }

        void updateSprite(Eel& eel, Transform2d& trans, const Velocity& vel, Sprite& sprite, BezierSpine& spine, const float angleToPlayer, const bool facePlayer) {
            const float mag = (vel.linear.magnitude() - 50.0f) / 100.0f;
            const float phaseSpeed = GameUtil::clamp(12.0f * mag, 6.0f, 12.0f);
            eel.phase += phaseSpeed * Universe::getScaledDeltaTime();

            spine = eelSpine(eel.phase);

            if (facePlayer) trans.rotation = GameUtil::moveTowardsAngle(trans.rotation, angleToPlayer, Universe::getScaledDeltaTime() * TURN_SPEED);
            sprite.flipped_v = trans.rotation > PI/2.0f || trans.rotation < -PI/2.0f;
        }

    }

    Entity eel(const Vec2 position, const uint32_t level) {
        const Transform2d trans(position);
        Sprite sprite(AssetStore::getEelTexture());
        sprite.setScale(2.0f);

        Eel eel{ .target = position, .lastTargetPick = Timestamp::longAgo(), .untilNextLunge = STATE_SWITCH };

        const auto spine = eelSpine(eel.phase);

        Components::HurtRegions hurt{ .layer = Combat::DamageLayer::Enemy };

        hurt.regions.resize(std::size(bodySamples), { .box = Geometry::LocalBox(Vec2::zero()) });
        updateHurtboxes(hurt, spine, trans, sprite);

        const std::uint64_t xpReward = RandomGen::randomNormalized() > 0.6 ? 1 : 0;

        return Universe::makeEntity(
            NamedEntity("eel"),
            trans,
            Velocity(),
            sprite,
            RenderLayer(0),
            std::move(hurt),
            Components::Health(40 * std::pow(level, 1.2)), spine,
            eel,
            Components::PostMortem{ .destroy = true, .experienceAward = xpReward },

            Components::DamageSource{
                .effect = Combat::DamageEffect(BASE_MELEE_DAMAGE * std::pow(level, 1.1), Combat::DamageKind::Regular, Combat::DamageLayer::Player, entt::null),
                .volumes = { getHeadBox(hurt) },
                .policy = Combat::HitPolicy{
                    .mode = Combat::HitMode::RepeatAfterInterval,
                    .interval = Duration::ofSeconds(0.5),
                },
                .hitParticles = ParticleDB::pop(),
            },

            Components::DamageSound{ .sound = AssetStore::getHitSound() },
            EnemyMarker{}
        );
    }

    void processEel(const entt::view<EelComponents>& view) {
        auto [player, pview] = getPlayer<const Transform2d>();

        if (player == entt::null) {
            return;
        }

        const auto playerPos = pview.get<const Transform2d>(player).position;

        for (auto [entity, eel, trans, vel, sprite, health, spine, hurt, dmgSource] : view.each()) {
            if (health.isDead()) continue;

            const auto direction = trans.position.directionTo(playerPos);
            const auto angle = direction.toAngle();

            const auto directionToTarget = trans.position.directionTo(eel.target, SPEED);

            if (eel.state == EelState::Stalking && eel.lastStateSwitch.hasElapsed(eel.untilNextLunge)) {
                eel.lastStateSwitch = Timestamp::now();

                eel.state = EelState::Lunging;
                eel.target = direction * LUNGE_SPEED;
                eel.untilNextLunge = Duration::ofSeconds(RandomGen::randomFloat(5.0f, 8.0f));
            }

            switch (eel.state) {
                case EelState::Stalking:
                    if (eel.lastTargetPick.hasElapsed(NEXT_TARGET)) {
                        eel.lastTargetPick = Timestamp::now();

                        eel.target = playerPos + Vec2::randomDirection(DISTANCE_FROM_PLAYER);
                    }
                    vel.linear = vel.linear.lerp(directionToTarget, Universe::getScaledDeltaTime() * ACCEL);
                    break;
                case EelState::Lunging:
                    vel.linear = eel.target;
                    if (eel.lastStateSwitch.hasElapsed(LUNGE_DURATION)) {
                        eel.state = EelState::Stalking;
                        eel.lastTargetPick = Timestamp::now();
                        vel.linear = Vec2::zero();
                    }

                    break;
            }

            const bool facePlayer = eel.state == EelState::Stalking;

            updateSprite(eel, trans, vel, sprite, spine, angle, facePlayer);
            updateHurtboxes(hurt, spine, trans, sprite);
            updateHitBox(dmgSource, hurt);
        }
    }
}
