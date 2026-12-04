#include "worm.h"

#include "assetstore.h"
#include "cinematic.h"
#include "combat/components.h"
#include "combat/projectiles/starbullet.h"
#include "enemies/enemies.h"
#include "enemies/enemyUtils.h"
#include "engine/standardcomponents.h"
#include "engine/universe.h"
#include "hud/components.h"
#include "scenes/scenes.h"

namespace Enemies {
    namespace {
        constexpr float SPEED = 400.0f;
        constexpr float FAR_DIST = 400.0f;
        constexpr float WANDER_DIST_THRESHOLD = 100.0f;
        constexpr float WANDER_DIST_THRESHOLD_SQ = WANDER_DIST_THRESHOLD * WANDER_DIST_THRESHOLD;
        constexpr Combat::Amount BASE_STAR_DAMAGE = 30;
        constexpr Combat::Amount BASE_MELEE_DAMAGE = 60;
        constexpr std::size_t BULLET_BURST_COUNT = 8;

        void updateSegments(Worm& worm, const Transform2d& trans, Components::HurtRegions& hurt, Components::DamageSource& dmgSource) {
            const Vec2 dim = worm.wormBodyTex->getDimensions();
            const float spacing = worm.scale * (dim.x - 8); // minus so they overlap a bit

            Vec2 prev = trans.position;
            for (size_t i = 0; i < worm.joints.size(); ++i) {
                const float length = i == 0 ? spacing * 0.5f : spacing;
                worm.joints[i] = prev + prev.directionTo(worm.joints[i], length); // joints are where each segment rotate from since from the center they look back
                prev = worm.joints[i];
            }

            worm.headAngle = (trans.position - worm.joints[0]).toAngle();

            for (size_t i = 0; i < worm.segments.size(); ++i) {
                const Vec2 front = worm.joints[i];
                const Vec2 back = worm.joints[i + 1];
                worm.segments[i].position = (front + back) * 0.5f;
                worm.segments[i].angle = (front - back).toAngle();
            }

            const bool hasDmgVolumes = !dmgSource.volumes.empty();

            const Vec2 dim2 = dim * 0.65;
            for (size_t i = 0; i < worm.segments.size(); ++i) {
                const Vec2 local = worm.segments.at(i).position - trans.position;
                const Geometry::LocalBox box(dim * worm.scale, local - (dim * worm.scale * 0.5f));
                hurt.regions[i].box = box;

                if (hasDmgVolumes) {
                    const Geometry::LocalBox box2(dim2 * worm.scale, local - (dim2 * worm.scale * 0.5f));
                    dmgSource.volumes[i] = box2;
                }
            }

            // for the head both hit and hurt boxes and half in size
            auto& headBox = hurt.regions[hurt.regions.size() - 1];
            const auto desiredHeadBox = Geometry::LocalBox(dim2 * worm.scale, -(dim2 * worm.scale * 0.5f));
            headBox.box = desiredHeadBox;
            if (hasDmgVolumes) {
                dmgSource.volumes[dmgSource.volumes.size() - 1] = desiredHeadBox;
            }
        }

        [[nodiscard]] Vec2 getPupilOffset(const Worm& worm, const Transform2d& trans, const std::optional<Transform2d*> ptrans) {
            if (worm.state == WormState::Dying) {
                return worm.pupilShake.offset(2);
            }

            Vec2 pupilOffset = Vec2::zero();
            if (ptrans.has_value()) {
                pupilOffset = trans.position.directionTo((*ptrans)->position, worm.scale * 2);
            }

            return pupilOffset;
        }

        void switchState(Worm& worm, const WormState state) {
            if (worm.state == state) return;
            worm.shootTimer.reset();

            worm.farStateDuration.resetWithDuration(Duration::ofSeconds(RandomGen::randomFloat(6, 8)));
            worm.state = state;
            worm.starRainStateDuration.reset();

            worm.lastStateSwitch = Timestamp::now();

            if (state == WormState::Dying) {
                worm.explodeTimer.reset();
                worm.smallExplosionTimer.reset();
            }
        }

        void checkFarStateSwitch(Worm& worm) {
            if (worm.farStateDuration.hasElapsed()) {

                if (RandomGen::randomBool()) switchState(worm, WormState::Squeezing);
                else switchState(worm, WormState::Wandering);

            }
        }
    }

    void processWorm(const entt::view<With<Worm, Transform2d, Components::Health, Components::HurtRegions, Components::DamageSource>>& view) {
        const auto [pentity, pview] = Enemies::getPlayer<Transform2d>();

        std::optional<Vec2> p_pos = std::nullopt;
        if (pentity != entt::null) {
            const auto& ptrans = pview.get<Transform2d>(pentity);
            p_pos = ptrans.position;
        }

        for (auto [entity, worm, trans, health, hurt, dmgSource] : view.each()) {
            if (p_pos.has_value()) {
                if (worm.state != WormState::Dying) {
                    const auto distance = (300 - trans.position.distance(*p_pos)) / 300.0f;
                    const auto desiredStrength = GameUtil::clamp(distance, 0.02f, 1.0f);
                    AssetStore::getPostProcessShader()->setField("aberrationStrength", desiredStrength);
                }

                if (worm.state == WormState::Far) worm.target = *p_pos;
            }

            switch (worm.state) {
                case WormState::Far: {
                    const auto desired = worm.target + Vec2::fromAngle(Universe::getGameTime(), FAR_DIST);
                    trans.position = trans.position.lerp(desired, Universe::getScaledDeltaTime());

                    if (worm.shootTimer.hasElapsed()) {
                        worm.shootTimer.resetWithDuration(Duration::ofSeconds(RandomGen::randomFloat(2, 3)));

                        Universe::defer([entity, pos = trans.position, target = worm.target] {
                            for (std::size_t i = 0; i < BULLET_BURST_COUNT; i++) {
                                const auto spawnPos = pos + Vec2::randomDirection(60);
                                const auto vel = spawnPos.directionTo(target, RandomGen::randomFloat(200, 260));

                                EntityDB::starbullet(Combat::DamageEffect(
                                    BASE_STAR_DAMAGE,
                                    Combat::DamageKind::Regular,
                                    Combat::DamageLayer::Player, entity), spawnPos, vel);
                            }
                        });
                    }
                    checkFarStateSwitch(worm);
                    break;
                }
                case WormState::Wandering: {
                    const auto direction = trans.position.directionTo(worm.target);
                    trans.rotation = GameUtil::moveTowardsAngle<float>(trans.rotation, direction.toAngle(), Universe::getScaledDeltaTime() * 4);

                    trans.position += Vec2::fromAngle(trans.rotation, SPEED * Universe::getScaledDeltaTime());
                    if (trans.position.distanceSquared(worm.target) < WANDER_DIST_THRESHOLD_SQ) {
                        if (p_pos.has_value()) {
                            worm.target = *p_pos + Vec2::randomDirection(RandomGen::randomFloat(300, 800));
                        }
                    }

                    if (p_pos.has_value() && worm.starRainTimer.hasElapsed()) {
                        worm.starRainTimer.reset();
                        Universe::defer([entity, target = *p_pos] {
                            for (std::size_t i = 0; i < BULLET_BURST_COUNT; i++) {
                                const auto spawnPos = target - Vec2(600, 600) + Vec2::randomDirection(200);
                                const auto vel = Vec2(1, 1).resize(300);

                                EntityDB::starbullet(Combat::DamageEffect(
                                    BASE_STAR_DAMAGE,
                                    Combat::DamageKind::Regular,
                                    Combat::DamageLayer::Player, entity), spawnPos, vel);
                            }
                        });
                    }

                    if (worm.starRainStateDuration.hasElapsed()) {
                        switchState(worm, WormState::Far);
                    }

                    break;
                }
                case WormState::Squeezing: {
                    const auto squeezeCoeff = 1 - GameUtil::scaledExponential<float>(worm.lastStateSwitch.normalizedElapsed(Duration::ofSeconds(25.0)), -2);
                    const auto desired = worm.target + Vec2::fromAngle(Universe::getGameTime()*2, FAR_DIST * squeezeCoeff);
                    trans.position = trans.position.moveTowards(desired, Universe::getScaledDeltaTime() * SPEED);

                    if (squeezeCoeff <= 0.2) switchState(worm, WormState::Far);

                    break;
                }
                case WormState::Dying: {
                    if (!dmgSource.volumes.empty()) {
                        dmgSource.volumes.clear();
                    }

                    if (worm.smallExplosionTimer.hasElapsedAdvance()) {
                        const auto& segmentToBoom = RandomGen::pick(worm.segments);

                        Particles::play(ParticleDB::explosion(), segmentToBoom.position);
                        AssetStore::getBoomSound()->play(RandomGen::randomFloat(0.8, 1.2));
                    }

                    if (worm.explodeTimer.hasElapsed()) {
                        for (auto& segment : worm.segments) {
                            Particles::play(ParticleDB::explosion(), segment.position, { .tint = PURPLE });
                        }

                        Universe::queueDestroy(entity);
                        AssetStore::getBoom2Sound()->play();
                    }
                    break;
                }
            }


            updateSegments(worm, trans, hurt, dmgSource);
        }

    }

    void drawWorm(const entt::view<With<Worm, Transform2d>>& view) {
        const auto [pentity, pview] = Enemies::getPlayer<Transform2d>();

        std::optional<Transform2d*> ptrans = std::nullopt;
        if (pentity != entt::null) {
            ptrans = &pview.get<Transform2d>(pentity);
        }

        for (auto [entity, worm, trans] : view.each()) {
            const auto wormBody = worm.wormBodyTex;
            const auto wormFace = worm.wormFaceTex;
            const auto wormPupil = worm.wormPupilTex;
            const auto wormPupilDead = worm.wormPupilDeadTex;
            const auto wormTail = worm.wormTailTex;

            const auto lastSegmentIndex = static_cast<std::int32_t>(worm.segments.size() - 1);
            for (std::int32_t i = lastSegmentIndex; i >= 0; i--) {
                const auto segment = worm.segments.at(i);

                const auto tex = i == lastSegmentIndex ? wormTail : wormBody;

                tex->render(segment.position, segment.angle, worm.scale, WHITE);
            }

            wormFace->render(trans.position, worm.headAngle, worm.scale, WHITE);

            const auto pupil = worm.state == WormState::Dying ? wormPupilDead : wormPupil;
            pupil->render(trans.position + getPupilOffset(worm, trans, ptrans), worm.headAngle, worm.scale, WHITE);
        }
    }

    Entity worm(const Vec2 position, const std::uint32_t level) {
        constexpr std::size_t segments = 25;

        Components::HurtRegions hurt{ .layer = Combat::DamageLayer::Enemy };
        hurt.regions.resize(segments+1, { .box = Geometry::LocalBox(Vec2::zero()) });
        auto& headBox = hurt.regions[hurt.regions.size() - 1];
        headBox.damageMultiplier = 2.0f;

        std::vector<Geometry::LocalBox> hitRegions{};
        hitRegions.resize(segments+1, { Geometry::LocalBox(Vec2::zero()) });

        return Universe::makeEntity(
            NamedEntity("worm"),
            Worm(position, segments, 2.0f, std::pow(level, 1.1), AssetStore::getWormBodyTexture(), AssetStore::getWormFaceTexture(), AssetStore::getWormPupilTexture(), AssetStore::getWormPupilDeadTexture(), AssetStore::getWormTailTexture()),
            Transform2d(position),
            Components::Health(1000 * std::pow(level, 1.2)),
            HUD::BossBar{ .name = "The Worm", .font = FontConfig(AssetStore::getJetbrainsMonoRegular(), 24, 1, true) },
            hurt,
            Components::DamageSource{
                .effect = Combat::DamageEffect(BASE_MELEE_DAMAGE * std::pow(level, 1.05), Combat::DamageKind::Regular, Combat::DamageLayer::Player, entt::null, YELLOW),
                .volumes = std::move(hitRegions),
                .policy = Combat::HitPolicy{
                    .mode = Combat::HitMode::RepeatAfterInterval,
                    .interval = Duration::ofSeconds(1),
                }
            },
            Components::PostMortem{ .destroy = false, .experienceAward = 5, .onDeath = [](const auto entity) {
                auto [trans, worm] = ECS::registry.try_get<Transform2d, Worm>(entity);
                if (trans && worm) {
                    switchState(*worm, WormState::Dying);

                    const auto threshold = worm->explodeTimer.getTriggerThreshold();

                    Universe::defer([pos = trans->position, life = threshold + Duration::ofSeconds(1)] {
                        Universe::makeEntity(
                            Cinematic::CameraFocus{
                                .zoom = 0.7f,
                            },
                            Transform2d(pos),
                            Transient(life)
                        );
                    });
                }

                SceneUtils::resetPostProcessShader();

            }},
            Components::DamageSound{ .sound = AssetStore::getHitSound() },
            EnemyMarker{ .boss = true }
        );
    }
}
