#ifndef SHAPESPACE_COMBAT_COMPONENTS_H
#define SHAPESPACE_COMBAT_COMPONENTS_H

#include <cstdint>
#include <vector>

#include "combat/types.h"
#include "engine/geometry.h"

namespace Components {
    class Health {
        uint32_t health;
        uint32_t maxHealth;
        bool alive = true;
        bool impervious = false;

    public:
        explicit Health(uint32_t maxHealth);

        [[nodiscard]] uint32_t getCurrentHealth() const {
            return health;
        }

        [[nodiscard]] uint32_t getMaxHealth() const {
            return maxHealth;
        }

        [[nodiscard]] double getHealthPercentage() const {
            return static_cast<double>(health) / static_cast<double>(maxHealth);
        }

        [[nodiscard]] bool isAlive() const {
            return alive;
        }

        [[nodiscard]] bool isImpervious() const {
            return impervious;
        }

        void applyDamage(uint32_t damage);
    };

    struct DamageSource {
        Damage::AttackInfo attack;
        std::vector<Geometry::LocalBox> hitboxes;
    };
}

#endif //SHAPESPACE_COMBAT_COMPONENTS_H
