#include "GameSpawner.h"

#include "cinematic.h"
#include "enemies/basicEnemy/BasicEnemy.h"
#include "enemies/eel/eel.h"
#include "enemies/worm/worm.h"
#include "engine/universe.h"
#include "hud/playerHud.h"
#include "powerups/powerups.h"

namespace {
    constexpr std::array<Entity(*)(Vec2, std::uint32_t), 2> choices = { Enemies::basicEnemy, Enemies::eel };
    constexpr std::array<Entity(*)(Vec2, std::uint32_t), 1> bosses = { Enemies::worm };

    constexpr float SPAWN_RADIUS = 400.0f;

    void spawn(const Entity entity, const Vec2 p_pos, const std::size_t level, const bool boss = false) {
        Universe::defer([entity, p_pos, level, boss] {
            if (!Universe::isValid(entity) || Cinematic::isActive()) return;

            const auto makeEntity = boss ? RandomGen::pick(bosses) : RandomGen::pick(choices);
            const auto position = boss ? p_pos + Vec2(0, -400) : p_pos + Vec2::randomDirection(SPAWN_RADIUS);

            const auto e = makeEntity(position, level);

            auto& spawner = ECS::registry.get<Combat::GameSpawner>(entity);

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
        if (HUD::isBossIndicatorOpen()) return;

        const auto pentity = ECS::registry.view<Player, Transform2d>().front();
        if (pentity == entt::null) return;

        const auto& ptrans = ECS::registry.get<Transform2d>(pentity);

        for (auto [entity, spawner] : spawners.each()) {

            std::erase_if(spawner.enemies, [](const Entity e) { return !Universe::isValid(e); });

            if (spawner.spacestationSpawnDelay.hasElapsedAdvance()) {
                Universe::defer([p_pos = ptrans.position] {
                    const auto pos = Vec2::randomDirection(400);
                    const auto vel = pos.directionTo(p_pos, 100);

                    EntityDB::spacestation(p_pos + pos, vel);
                });
            }

            if (spawner.spawnsSoFar < spawner.killsToProgress && spawner.spawnDelay.hasElapsedAdvance()) {
                spawn(entity, ptrans.position, spawner.wave, spawner.isBossWave);
            }

            if (spawner.spawnsSoFar == spawner.killsToProgress && spawner.enemies.empty()) {
                spawner.spawnsSoFar = 0;
                if (spawner.isBossWave) {
                    spawner.isBossWave = false;
                    spawner.wave += 1;
                    spawner.killsToProgress = RandomGen::randomSizet(10, 30);
                } else {
                    spawner.isBossWave = true;
                    spawner.killsToProgress = 1;

                    HUD::bossIndicator("INCOMING THREAT");
                }
            }
        }
    }
}
