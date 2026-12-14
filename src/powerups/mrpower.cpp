#include "powerups/mrpower.h"
#include "combat/components.h"
#include "engine/ECS.h"
#include "engine/standardcomponents.h"
#include "engine/universe.h"
#include "player.h"
#include "powerups/powerups.h"
#include <string>
#include <string_view>

namespace PowerupDB {
    void MrPower::onAdd(Entity owner) {
        auto [health, sprite] = ECS::registry.try_get<Components::Health, Sprite>(owner);
        if (!health || !sprite) return;

        health->setImpervious(true);
        sprite->setTint(GREEN);
        sprite->scale = PlayerConstants::SCALE * 2;

        duration.reset();
    }

    void MrPower::onRemove(Entity owner) {
        if (auto* stats = ECS::registry.try_get<Combat::CombatStats>(owner)) {
            stats->powerMode = false;
        }
        auto [health, sprite] = ECS::registry.try_get<Components::Health, Sprite>(owner);
        if (health) {
            health->setImpervious(false); // this could happen at a bad time (when boss is defeated and bullets are headed towards the player) FIXME at some point
        }
        if (sprite) {
            sprite->setTint(WHITE);
            sprite->scale = PlayerConstants::SCALE;
        }
    }

    void MrPower::tick(Entity owner, float dt) {
        auto* health = ECS::registry.try_get<Components::Health>(owner); // in tick because if a boss is defeated, Impervious get set to false after cutscene
        if (!health) return;

        health->setImpervious(true);

        if (healthTick.hasElapsedAdvance()) {
            health->applyHealing(10);
        }

        if (duration.hasElapsed()) {
            auto* inv = ECS::registry.try_get<Powerups::PowerupInventory>(owner);
            if (inv) {
                const std::string_view n = name();
                Universe::defer([inv, owner, n] {
                    Powerups::revoke(*inv, owner, n);
                });
            }
        }
    }
}
