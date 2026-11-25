#ifndef SHAPESPACE_SPAWNERS_H
#define SHAPESPACE_SPAWNERS_H
#include <vector>

#include "enemies/enemies.h"
#include "enemies/enemyUtils.h"
#include "engine/ecslayer.h"
#include "engine/universe.h"

namespace Combat {
    namespace {

        // todo, send in health bonus perhaps
        constexpr std::array<Entity(*)(Vec2, std::uint32_t), 2> choices = { Enemies::basicEnemy, Enemies::eel };

        constexpr float SPAWN_RADIUS = 300.0f;
    }

    struct StandardSpawner {
        std::size_t maxEnemies = 30;
        std::vector<Entity> enemies{};
        Timestamp lastSpawn = Timestamp::now();
        Duration spawnDelay = Duration::zero();

        explicit StandardSpawner(const std::size_t maxEnemies) : maxEnemies(maxEnemies) {
        }
    };

    inline Entity standardSpawner(const std::size_t maxEnemies) {
        return Universe::makeEntity(
            StandardSpawner(maxEnemies)
        );
    }
}

namespace CombatSystems {
    inline void processStandardSpawner(const entt::view<With<Combat::StandardSpawner>>& spawners) {
        const auto [pentity, pview] = Enemies::getPlayer<Transform2d>(); // cleanup
        if (pentity == entt::null) return;

        const auto playerTrans = pview.get<Transform2d>(pentity);

        for (auto [entity, spawner] : spawners.each()) {
            std::erase_if(spawner.enemies, [](const Entity e) { return !Universe::isValid(e); });
            if (spawner.enemies.size() >= spawner.maxEnemies) continue;

            if (spawner.lastSpawn.hasElapsed(spawner.spawnDelay)) {
                spawner.lastSpawn = Timestamp::now();
                spawner.spawnDelay = Duration::ofSeconds(RandomGen::randomFloat(1, 5));

                Universe::defer([playerPos = playerTrans.position, spawnerEntity = entity] {
                    if (!Universe::isValid(spawnerEntity)) return;
                    const auto makeEnemy = RandomGen::pick(Combat::choices);
                    const auto offset = playerPos + Vec2::randomDirection(Combat::SPAWN_RADIUS);
                    const auto e = makeEnemy(offset, 50);

                    if (auto* s = ECSLayer::registry.try_get<Combat::StandardSpawner>(spawnerEntity))
                        s->enemies.push_back(e);
                });
            }
        }
    }
}

#endif //SHAPESPACE_SPAWNERS_H
