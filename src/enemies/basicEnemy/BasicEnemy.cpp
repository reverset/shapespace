#include "BasicEnemy.h"

#include "player.h"

namespace Enemies {
    const float SPEED = 50.0f; // perhaps an enemy properties component
    const float ACCEL = 300.0f;

    void processBasicEnemy(const entt::view<BasicEnemyComponents> view) {
        const auto players = ECSLayer::registry.view<const Player, const Transform2d>();
        const Entity player = players.front();

        if (player == entt::null) {
            return;
        }

        const auto playerPos = players.get<const Transform2d>(player).position;

        for (auto [entity, trans, vel, health] : view.each()) {
            const auto direction = trans.position.directionTo(playerPos, SPEED);

            vel.velocity = vel.velocity.moveTowards(direction, Universe::getScaledDeltaTime() * ACCEL);
        }
    }
}
