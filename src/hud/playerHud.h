#ifndef SHAPESPACE_PLAYERHUD_H
#define SHAPESPACE_PLAYERHUD_H

#include "player.h"
#include "entt/entity/view.hpp"

namespace HUD {

}

namespace HUDSystems {
    void updateHealthOverlay(const entt::view<With<Player, const Components::Health>>&);
    void drawHealth(const entt::view<With<Player, const Components::Health>>&);

    void registerAll();
}


#endif //SHAPESPACE_PLAYERHUD_H
