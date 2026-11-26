#ifndef SHAPESPACE_STRENGTH_H
#define SHAPESPACE_STRENGTH_H
#include "powerups.h"

namespace PowerupDB {
    struct Strength : Powerups::Powerup {
        [[nodiscard]] std::string_view name() const override {
            return "Strength";
        }

        [[nodiscard]] std::uint64_t maxLevel() const override {
            return 20;
        }

        [[nodiscard]] std::uint64_t levelCost() const override {
            return 5;
        }

        void contribute(Combat::CombatStats& stats) const override {
            stats.damageMult *= std::max(level * 0.5f, 1.0f);
        }
    };
}

#endif //SHAPESPACE_STRENGTH_H
