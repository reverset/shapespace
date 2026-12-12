#ifndef SHAPESPACE_GAMESPAWNER_H
#define SHAPESPACE_GAMESPAWNER_H

#include "engine/ECS.h"
#include "engine/timer.h"
#include "engine/universe.h"

namespace Combat {
    struct GameSpawner {
        std::size_t killsToProgress = 30;
        std::vector<Entity> enemies{};
        std::size_t spawnsSoFar = 0;
        GameTimer spawnDelay = GameTimer::ofGameTime(Duration::ofSeconds(1));
        GameTimer spacestationSpawnDelay = GameTimer::ofGameTime(Duration::ofSeconds(30));
        std::size_t bossIndex = 0;
        bool isBossWave = false;
        std::size_t wave = 1;
    };

    Entity gameSpawner();
}

namespace CombatSystems {
    void processGameSpawner(const entt::view<With<Combat::GameSpawner>>&);
}

#endif //SHAPESPACE_GAMESPAWNER_H
