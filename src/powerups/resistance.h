#ifndef SHAPESPACE_RESISTANCE_H
#define SHAPESPACE_RESISTANCE_H
#include "powerups.h"

namespace PowerupDB {
    struct Resistance : Powerups::Powerup {
        [[nodiscard]] std::string_view name() const override {
            return "Resistance";
        }

        [[nodiscard]] std::string_view description() const override {
            return "Decreases incoming damage. Reduction scales with level.";
        }

        [[nodiscard]] std::uint64_t maxLevel() const override {
            return 20;
        }

        [[nodiscard]] std::uint64_t levelCost() const override {
            return 3;
        }

        void contribute(Combat::CombatStats& stats) const override {
            stats.damageTakenMult *= std::pow(0.9, level);
        }
    };
}

#endif //SHAPESPACE_RESISTANCE_H
