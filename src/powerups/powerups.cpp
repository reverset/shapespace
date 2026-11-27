#include "powerups.h"

#include "blahaj.h"
#include "squiggy.h"

void Powerups::Powerup::onAddPre(const Entity owner) {
    recomputeStats(owner);
    onAdd(owner);
}

namespace PowerupSystems {

    void processPowerups(const entt::view<With<Powerups::PowerupInventory>>& view) {
        for (auto [entity, inv] : view.each()) {
            for (const auto& powerup : inv.powerups) {
                powerup->tick(entity, Universe::getScaledDeltaTime());
            }
        }
    }

    void registerAll() {
        Universe::onUpdate
            .registerSystem<Powerups::PowerupInventory>(processPowerups)
            .registerSystem<Blahaj::Blahaj, Transform2d, Velocity, Sprite>(processBlahaj)
            .registerSystem<Squiggy::Squiggy, Transform2d, Velocity, Sprite>(processSquiggy);
    }
}
