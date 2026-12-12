#ifndef SHAPESPACE_POWERUPS_H
#define SHAPESPACE_POWERUPS_H
#include <memory>
#include <span>
#include <string_view>
#include <vector>

#include "combat/stats.h"
#include "engine/logging.h"
#include "engine/standardcomponents.h"

namespace Powerups {
    struct Powerup {
        virtual ~Powerup() = default;

        std::size_t level = 1;

        void onAddPre(Entity owner);

        [[nodiscard]] virtual std::string_view name() const = 0;

        [[nodiscard]] virtual std::string_view description() const = 0;

        [[nodiscard]] virtual std::uint64_t maxLevel() const {
            return 0;
        }

        [[nodiscard]] virtual std::uint64_t levelCost() const {
            return 0;
        }

        virtual void contribute(Combat::CombatStats&) const {}

        virtual void onLevelChanged(Entity owner) {}
        virtual void onAdd(Entity owner) {}
        virtual void onRemove(Entity owner) {}
        virtual void tick(Entity owner, float dt) {}

        [[nodiscard]] bool upgradeAllowed() const {
            return level < maxLevel();
        }

        [[nodiscard]] bool isMaxLevel() const {
            return level >= maxLevel();
        }
    };

    struct PowerupInventory {
        PowerupInventory() = default;
        explicit PowerupInventory(std::vector<std::unique_ptr<Powerup>> p) : powerups(std::move(p)) {
        }

        // EnTT being annoying
        PowerupInventory(PowerupInventory&&) noexcept = default;
        PowerupInventory& operator=(PowerupInventory&&) noexcept = default;
        PowerupInventory(const PowerupInventory&) = delete;
        PowerupInventory& operator=(const PowerupInventory&) = delete;

        std::vector<std::unique_ptr<Powerup>> powerups;
    };

    inline void recomputeStats(const Entity e) {
        Combat::CombatStats combatStats;
        for (const auto& p : ECS::registry.get<PowerupInventory>(e).powerups) p->contribute(combatStats);
        ECS::registry.emplace_or_replace<Combat::CombatStats>(e, combatStats);
    }

    inline void callOnAdd(const Entity owner, PowerupInventory& inv) {
        for (auto& p : inv.powerups) p->onAddPre(owner);
    }

    inline void levelUp(const Entity owner, Powerup& powerup) {
        powerup.level++;
        recomputeStats(owner);
        powerup.onLevelChanged(owner);
    }

    using PowerupFactory = std::unique_ptr<Powerup>(*)();

    [[nodiscard]] std::span<const PowerupFactory> catalog();

    [[nodiscard]] inline bool owns(const PowerupInventory& inv, const std::string_view name) {
        for (const auto& p : inv.powerups) {
            if (p->name() == name) return true;
        }
        return false;
    }

    [[nodiscard]] std::vector<std::size_t> available(Entity owner);

    // must not be called while the universe is busy
    void grant(Entity owner, std::unique_ptr<Powerup> powerup);

    inline void revoke(PowerupInventory& inv, const Entity owner, const std::string_view name) {
        bool found = false;
        for (auto iter = inv.powerups.begin(); iter != inv.powerups.end(); iter++) {
            auto& powerup = *iter;
            if (powerup->name() == name) {
                powerup->onRemove(owner);
                inv.powerups.erase(iter);

                found = true;
                break;
            }
        }
        if (found) {
            recomputeStats(owner);
        } else {
            Logging::logWarn("Attempted to remove powerup that was not present: {}", name);
        }

    }

    struct ExperienceTracker {
        std::uint64_t experience;
    };
}

namespace EntityDB {
    struct SpacestationComponent {};

    Entity spacestation(Vec2 position, Vec2 velocity);
}

namespace PowerupSystems {
    void processPowerups(const entt::view<With<Powerups::PowerupInventory>>& view);
    void processSpacestation(const entt::view<With<EntityDB::SpacestationComponent, const Transform2d>>&);
    void registerAll();
}

#endif //SHAPESPACE_POWERUPS_H
