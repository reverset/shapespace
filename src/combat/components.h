#ifndef SHAPESPACE_COMBAT_COMPONENTS_H
#define SHAPESPACE_COMBAT_COMPONENTS_H

#include <cstdint>
#include <vector>

#include "engine/geometry.h"
#include "types.h"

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

        [[nodiscard]] bool isDead() const {
            return !alive;
        }

        [[nodiscard]] bool isImpervious() const {
            return impervious;
        }

        void applyDamage(uint32_t damage);
    };

    struct DamageSource {
        Combat::DamageEffect effect;
        std::vector<Geometry::LocalBox> volumes;
        Combat::HitPolicy policy; // TODO
    };

    struct HurtRegion {
        Geometry::LocalBox box;
        float damageMultiplier = 1.0f;

        int priority = 0; // TODO
    };

    struct HurtRegions {
        std::vector<HurtRegion> regions;
    };

    struct DestroyOnHit {};
}

#endif //SHAPESPACE_COMBAT_COMPONENTS_H
