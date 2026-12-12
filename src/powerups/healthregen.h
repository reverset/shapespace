#ifndef SHAPESPACE_HEALTHREGEN_H
#define SHAPESPACE_HEALTHREGEN_H
#include "powerups.h"

namespace PowerupDB {
    struct HealthRegeneration : Powerups::Powerup {
        [[nodiscard]] std::string_view name() const override {
            return "Health Regeneration";
        }

        [[nodiscard]] std::string_view description() const override {
            return "Regenerate health over time. Effectiveness increases with level.";
        }

        [[nodiscard]] std::uint64_t maxLevel() const override {
            return 40;
        }

        [[nodiscard]] std::uint64_t levelCost() const override {
            return 1;
        }

        void contribute(Combat::CombatStats& stats) const override {
            stats.regenPerSec += level * 1.2;
        }
    };
}

#endif //SHAPESPACE_HEALTHREGEN_H
