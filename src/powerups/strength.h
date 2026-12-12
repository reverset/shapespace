#ifndef SHAPESPACE_STRENGTH_H
#define SHAPESPACE_STRENGTH_H
#include "powerups.h"

namespace PowerupDB {
    struct Strength : Powerups::Powerup {
        [[nodiscard]] std::string_view name() const override {
            return "Strength";
        }

        [[nodiscard]] std::string_view description() const override {
            return "Increases damage output of you and your pets.";
        }

        [[nodiscard]] std::uint64_t maxLevel() const override {
            return 20;
        }

        [[nodiscard]] std::uint64_t levelCost() const override {
            return 5;
        }

        void contribute(Combat::CombatStats& stats) const override {
            stats.damageMult *= std::pow(level+1, 1.2);
        }
    };
}

#endif //SHAPESPACE_STRENGTH_H
