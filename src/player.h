#ifndef SHAPESPACE_PLAYER_H
#define SHAPESPACE_PLAYER_H

#include "engine/universe.h"
#include "engine/standardcomponents.h"
#include "entities.h"
#include "combat/types.h"

// TODO clean up into a separate compilation unit!

struct Player {
    GameTimer dashTimer = GameTimer::ofGameTime(Duration::ofSeconds(3), false);
    GameTimer shootCooldown = GameTimer::ofGameTime(Duration::ofSeconds(0.2));
};

namespace PlayerSystems {
    Entity player(Vec2 position);

    void playerTick(Entity e, Player& player, Transform2d& trans, Velocity& vel);

    inline void registerAll() {
        Universe::onUpdate
            .registerSystemNoView<Player, Transform2d, Velocity>(playerTick);
    }
}

#endif //SHAPESPACE_PLAYER_H
