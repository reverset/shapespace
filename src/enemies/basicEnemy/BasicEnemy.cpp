#include "BasicEnemy.h"

#include "player.h"
#include "enemies/enemyUtils.h"

namespace Enemies {
    const float SPEED = 50.0f; // perhaps an enemy properties component
    const float BULLET_SPEED = 200.0f;
    const float ACCEL = 300.0f;

    void processBasicEnemy(const entt::view<BasicEnemyComponents> view) {
        auto [player, pview] = getPlayer<const Transform2d>();

        if (player == entt::null) {
            return;
        }

        const auto playerPos = pview.get<const Transform2d>(player).position;

        for (auto [entity, enemy, trans, vel, health] : view.each()) {
            const auto direction = trans.position.directionTo(playerPos, SPEED);

            vel.velocity = vel.velocity.moveTowards(direction, Universe::getScaledDeltaTime() * ACCEL);

            if (enemy.lastFired.hasElapsed(enemy.shootCooldown)) {
                enemy.lastFired = Timestamp::now();

                Universe::defer([entity, bulletPos = trans.position, bulletVel = direction.resize(BULLET_SPEED)] {
                    EntityDB::bullet(
                        Combat::DamageEffect(5, Combat::DamageKind::Regular, Combat::DamageLayer::Player, entity),
                        bulletPos, bulletVel
                    );
                });
            }
        }
    }
}
