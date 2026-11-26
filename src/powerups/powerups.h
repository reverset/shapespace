#ifndef SHAPESPACE_POWERUPS_H
#define SHAPESPACE_POWERUPS_H
#include <vector>

#include "combat/stats.h"
#include "engine/standardcomponents.h"

namespace Powerups {

    struct Powerup {
        virtual ~Powerup() = default;

        std::size_t level = 1;

        void onAddPre(Entity owner);

        [[nodiscard]] virtual std::string_view name() const = 0;
        virtual void contribute(Combat::CombatStats&) const {}

        virtual void onLevelChanged(Entity owner) {}
        virtual void onAdd(Entity owner) {}
        virtual void onRemove(Entity owner) {}
        virtual void tick(Entity owner, float dt) {}
    };

    struct PowerupInventory {
        PowerupInventory() = default;
        explicit PowerupInventory(std::vector<std::unique_ptr<Powerup>> p) : powerups(std::move(p)) {}

        // EnTT being annoying
        PowerupInventory(PowerupInventory&&) noexcept = default;
        PowerupInventory& operator=(PowerupInventory&&) noexcept = default;
        PowerupInventory(const PowerupInventory&) = delete;
        PowerupInventory& operator=(const PowerupInventory&) = delete;

        std::vector<std::unique_ptr<Powerup>> powerups;
    };

    inline void recomputeStats(const Entity e) {
        Combat::CombatStats combatStats;
        for (const auto& p : ECSLayer::registry.get<PowerupInventory>(e).powerups) p->contribute(combatStats);
        ECSLayer::registry.emplace_or_replace<Combat::CombatStats>(e, combatStats);
    }
}

namespace PowerupSystems {
    void processPowerups(const entt::view<With<Powerups::PowerupInventory>>& view);
    void registerAll();
}

#endif //SHAPESPACE_POWERUPS_H
