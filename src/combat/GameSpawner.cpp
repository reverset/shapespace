#include "GameSpawner.h"

#include "enemies/enemyUtils.h"
#include "enemies/basicEnemy/BasicEnemy.h"
#include "enemies/eel/eel.h"
#include "enemies/worm/worm.h"
#include "engine/universe.h"

namespace {
    constexpr std::array<Entity(*)(Vec2, std::uint32_t), 2> choices = { Enemies::basicEnemy, Enemies::eel };
    constexpr std::array<Entity(*)(Vec2, std::uint32_t), 1> bosses = { Enemies::worm };

    constexpr float SPAWN_RADIUS = 400.0f;

    void spawn(const Entity entity, const Vec2 p_pos, const bool boss = false) {
        Universe::defer([entity, p_pos, boss] {
            if (!Universe::isValid(entity)) return;

            const auto makeEntity = boss ? RandomGen::pick(bosses) : RandomGen::pick(choices);
            const auto position = boss ? p_pos + Vec2(0, -400) : p_pos + Vec2::randomDirection(SPAWN_RADIUS);

            const auto e = makeEntity(position, 1);

            auto& spawner = ECSLayer::registry.get<Combat::GameSpawner>(entity);

            spawner.enemies.push_back(e);
            spawner.spawnsSoFar += 1;
        });
    }
}

namespace Combat {
    Entity gameSpawner() {
        return Universe::makeEntity(
            GameSpawner{ .killsToProgress = RandomGen::randomSizet(10, 30) }
        );
    }
}

namespace CombatSystems {
    void processGameSpawner(const entt::view<With<Combat::GameSpawner>>& spawners) {
        const auto pentity = ECSLayer::registry.view<Player, Transform2d>().front();
        if (pentity == entt::null) return;

        const auto& ptrans = ECSLayer::registry.get<Transform2d>(pentity);

        for (auto [entity, spawner] : spawners.each()) {
            std::erase_if(spawner.enemies, [](const Entity e) { return !Universe::isValid(e); });

            if (spawner.spawnsSoFar < spawner.killsToProgress && spawner.spawnDelay.hasElapsedAdvance()) {
                spawn(entity, ptrans.position, spawner.isBossWave);
            }

            if (spawner.spawnsSoFar == spawner.killsToProgress && spawner.enemies.empty()) {
                spawner.spawnsSoFar = 0;
                if (spawner.isBossWave) {
                    spawner.isBossWave = false;
                    spawner.killsToProgress = RandomGen::randomSizet(10, 30);
                } else {
                    spawner.isBossWave = true;
                    spawner.killsToProgress = 1;
                }
            }
        }
    }
}
