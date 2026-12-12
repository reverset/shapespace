#ifndef SHAPESPACE_MRPOWER_H
#define SHAPESPACE_MRPOWER_H

#include "combat/stats.h"
#include "engine/timer.h"
#include "engine/universe.h"
#include "powerups/powerups.h"

namespace PowerupDB {
    struct MrPower : Powerups::Powerup  {
        [[nodiscard]] std::string_view name() const override {
            return "Mr. P's Power";
        }

        [[nodiscard]] std::string_view description() const override {
            return "Become unstoppable for 10 seconds.";
        }

        [[nodiscard]] std::uint64_t maxLevel() const override {
            return 1;
        }

        [[nodiscard]] std::uint64_t levelCost() const override {
            return 0;
        }

        void contribute(Combat::CombatStats& stats) const override {
            stats.powerMode = true;
        }

        void onAdd(Entity owner) override;
        void onRemove(Entity owner) override;
        void tick(Entity owner, float dt) override;

    private:
        GameTimer duration = GameTimer::ofGameTime(Duration::ofSeconds(10));
        GameTimer healthTick = GameTimer::ofGameTime(Duration::ofSeconds(0.2));
    };
}

#endif
