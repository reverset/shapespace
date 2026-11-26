#ifndef SHAPESPACE_PLAYER_H
#define SHAPESPACE_PLAYER_H

#include "assetstore.h"
#include "engine/universe.h"
#include "engine/standardcomponents.h"
#include "entities.h"
#include "particlePresets.h"
#include "combat/components.h"
#include "combat/types.h"
#include "combat/projectiles/starbullet.h"
#include "powerups/blahaj.h"
#include "powerups/healthregen.h"
#include "powerups/powerups.h"
#include "powerups/resistance.h"
#include "powerups/strength.h"
#include "scenes/defeat.h"

// TODO clean up into a separate compilation unit!

struct Player {
    GameTimer dashTimer = GameTimer::ofGameTime(Duration::ofSeconds(3), false);
    GameTimer shootCooldown = GameTimer::ofGameTime(Duration::ofSeconds(0.2));
};

namespace PlayerSystems {
    inline Entity make(const Vec2 position) {
        const auto res = AssetStore::getShip9Texture();
        constexpr Vec2 hitboxSize = Vec2::square(20.0f);

        std::vector<std::unique_ptr<Powerups::Powerup>> powerups;
        powerups.push_back(std::make_unique<PowerupDB::HealthRegeneration>());
        powerups.push_back(std::make_unique<PowerupDB::Resistance>());
        powerups.push_back(std::make_unique<PowerupDB::Strength>());
        powerups.push_back(std::make_unique<PowerupDB::BlahajPowerup>());

        const Entity e = Universe::makeEntity(
            Sprite(res).setScale(0.2f),
            RenderLayer(1),
            Transform2d(position),
            Velocity(),
            Powerups::PowerupInventory(std::move(powerups)),

            Player{},
            Components::Health(100),
            Components::HurtRegions{
                .layer = Combat::DamageLayer::Player,
                .regions = { Components::HurtRegion{ .box = Geometry::LocalBox(hitboxSize, hitboxSize * -0.5f) } }
            },

            Components::PostMortem({ .destroy = true, .onDeath = [](const auto p) {
                const auto& trans = ECSLayer::registry.get<Transform2d>(p);
                Particles::play(ParticleDB::explosion(), trans.position);

                Universe::defer([] {
                    Scenes::defeat();
                });
            } }),

            Components::DamageSound { .sound = AssetStore::getPunchSound() },
            Powerups::ExperienceTracker{ .experience = 0 }
        );

        auto& inv = ECSLayer::registry.get<Powerups::PowerupInventory>(e);
        Powerups::callOnAdd(e, inv);

        return e;
    }

    static void playerTick(const Entity e, Player& player, Transform2d& trans, Velocity& vel) {
        if (Universe::isPaused()) return;

        const auto input = Universe::getInputManager();
        vel.linear = input->testVec2Bind(KeyboardAndMouse, "move") * 100.0f;

        const auto mousePos = Universe::getMouseWorldPosition();

        if (IsMouseButtonDown(0) && player.shootCooldown.hasElapsedAdvance()) {
            Universe::defer([pos = trans.position, e, mousePos] {

                const auto bulletVel = pos.directionTo(mousePos, 400);

                EntityDB::bullet(Combat::DamageEffect(10, Combat::DamageKind::Regular, Combat::DamageLayer::Enemy, e),
                    pos, bulletVel, SKYBLUE
                );
            });
        }

        if (Universe::getInputManager()->testBooleanBind(KeyboardAndMouse, "dash")) {
            if (!vel.linear.isApproxZero() && (player.dashTimer.hasElapsed() || !player.dashTimer.isRunning())) {
                Particles::play(ParticleDB::ring(), trans.position);
                player.dashTimer.reset();
                trans.position += vel.linear.resize(70);
            }
        }

        trans.rotation = trans.position.directionTo(mousePos).toAngle() - PI/2.0f;

        const auto camera = Universe::getCamera();
        auto& camPos = camera->target;
        camPos = Vec2(camPos).lerp(trans.position, Universe::getScaledDeltaTime() * 5);

        const auto desiredZoom = GameUtil::lerp(camera->zoom, 1 - vel.linear.magnitudeSquared() / 100000.0f, Universe::getScaledDeltaTime() * 2.0f);
        camera->zoom = GameUtil::clamp(desiredZoom, 0.5f, 1.0f);
    }

    // only one player so no need to use to iterator mode
    // inline void playerTick(entt::view<With<const Player, Transform2d>> p) {
    //     p.each([](Transform2d& trans) {
    //         const auto input = Universe::getInputManager();
    //         trans.position += input->testVec2Bind(KeyboardAndMouse, "move") * (100.0f * Universe::getScaledDeltaTime());
    //     });
    // }

    inline void registerAll() {
        Universe::onUpdate
            .registerSystemNoView<Player, Transform2d, Velocity>(playerTick);
    }
}

#endif //SHAPESPACE_PLAYER_H
