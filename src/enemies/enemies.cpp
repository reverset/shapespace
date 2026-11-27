#include "enemies.h"

namespace Enemies {
    std::optional<std::tuple<Entity, Vec2>> findClosestEnemy(const Vec2 pos) {
        std::optional<Vec2> closestPos = std::nullopt;
        Entity closestEntity = entt::null;
        float closestDistSq = std::numeric_limits<float>::max();

        for (const auto [e, _1, enemyTrans] : ECSLayer::registry.view<const EnemyMarker, const Transform2d>().each()) {
            const float distSq = enemyTrans.position.distanceSquared(pos);
            if (distSq < closestDistSq) {
                closestDistSq = distSq;
                closestPos = enemyTrans.position;
                closestEntity = e;
            }
        }

        return closestPos.transform([&](Vec2& x) {
            return std::tuple{ closestEntity, x };
        });
    }
}
