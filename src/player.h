#ifndef SHAPESPACE_PLAYER_H
#define SHAPESPACE_PLAYER_H

#include "assetstore.h"
#include "engine/universe.h"
#include "engine/standardcomponents.h"
#include "entities.h"
#include "combat/components.h"
#include "combat/types.h"

struct Player {};

namespace PlayerSystems {
    inline Entity make(const Vec2 position) {
        const auto res = AssetStore::getBlankTexture(); // TODO
        const auto hitboxSize = res->getDimensions();

        return Universe::makeEntity(
            Sprite(res),
            RenderLayer(1),
            Transform2d(position),

            Player{},
            Components::Health(100).setImpervious(true),
            Components::HurtRegions{
                .layer = Combat::DamageLayer::Player,
                .regions = { Components::HurtRegion{ .box = Geometry::LocalBox(hitboxSize, hitboxSize * -0.5f) } }
            }
        );
    }

    static void playerTick(const Entity e, Transform2d& trans) {
        const auto input = Universe::getInputManager();
        trans.position += input->testVec2Bind(KeyboardAndMouse, "move") * (100.0f * Universe::getScaledDeltaTime());

        if (IsMouseButtonPressed(0)) {
            Universe::defer([pos = trans.position, e] {

                const auto mousePos = Universe::getMouseWorldPosition();
                const auto vel = pos.directionTo(mousePos, 400);

                EntityDB::bullet(Combat::DamageEffect(10, Combat::DamageKind::Regular, Combat::DamageLayer::Enemy, e),
                    pos, vel, SKYBLUE
                );
            });
        }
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
            .registerSystemNoView<Player, Transform2d>(playerTick);
    }
}

#endif //SHAPESPACE_PLAYER_H
