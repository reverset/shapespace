#ifndef SHAPESPACE_ENEMYUTILS_H
#define SHAPESPACE_ENEMYUTILS_H
#include <tuple>

#include "player.h"
#include "engine/ecslayer.h"

namespace Enemies {
    template <typename... T>
    std::tuple<Entity, entt::view<With<const Player, T...>>> getPlayer() {
        const auto players = ECSLayer::registry.view<const Player, T...>();
        const Entity player = players.front();

        return std::make_tuple(player, players);
    }
}

#endif //SHAPESPACE_ENEMYUTILS_H
