#include "BasicEnemy.h"

#include "enemies/enemyUtils.h"
#include "entities.h"

namespace Enemies {
    namespace {
        constexpr float SPEED = 50.0f; // perhaps an enemy properties component
        constexpr float BULLET_SPEED = 200.0f;
        constexpr float ACCEL = 300.0f;

        constexpr float STOPPING_DIST = 100.0f;
        constexpr float STOPPING_DIST_SQ = STOPPING_DIST * STOPPING_DIST;

        constexpr Combat::Amount BASE_DAMAGE = 5;
    }

    void processBasicEnemy(const entt::view<BasicEnemyComponents>& view) {
        auto [player, pview] = getPlayer<const Transform2d>();

        if (player == entt::null) {
            return;
        }

        const auto playerPos = pview.get<const Transform2d>(player).position;

        for (auto [entity, enemy, trans, vel, health] : view.each()) {
            if (health.isDead()) continue;

            const auto direction = trans.position.directionTo(playerPos, SPEED);

            if (trans.position.distanceSquared(playerPos) > STOPPING_DIST_SQ) {
                vel.linear = vel.linear.moveTowards(direction, Universe::getScaledDeltaTime() * ACCEL);
            } else {
                vel.linear = vel.linear.moveTowardsMagnitude(0, Universe::getScaledDeltaTime() * ACCEL);
            }


            if (enemy.lastFired.hasElapsed(enemy.shootCooldown)) {
                enemy.lastFired = Timestamp::now();

                Universe::defer([entity, bulletPos = trans.position, bulletVel = direction.resize(BULLET_SPEED), damageCoeff = enemy.damageCoeff] {
                    EntityDB::bullet(
                        Combat::DamageEffect(BASE_DAMAGE * damageCoeff, Combat::DamageKind::Regular, Combat::DamageLayer::Player, entity),
                        bulletPos, bulletVel, PINK
                    );
                });
            }
        }
    }
}
