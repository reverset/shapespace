#ifndef SHAPESPACE_COMBAT_COMPONENTS_H
#define SHAPESPACE_COMBAT_COMPONENTS_H

#include <cstdint>
#include <unordered_map>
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

        Health& setImpervious(const bool impervious) { // this function needs some kind of priority or level parameter, so that multiple things that enable/disable this don't interfere with each other.
            this->impervious = impervious;
            return *this;
        }

        [[nodiscard]] bool isMaxHealth() const {
            return health == maxHealth;
        }

        [[nodiscard]] uint32_t getCurrentHealth() const {
            return health;
        }

        [[nodiscard]] uint32_t getMaxHealth() const {
            return maxHealth;
        }

        [[nodiscard]] float getHealthPercentage() const {
            return static_cast<float>(health) / static_cast<float>(maxHealth);
        }

        [[nodiscard]] float getDeadPercentage() const {
            return 1.0f - getHealthPercentage();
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

        void revive() {
            if (isDead()) return;

            health = maxHealth;
            alive = true;
        }

        void applyDamage(uint32_t damage);
        void applyHealing(uint32_t healing);
    };

    struct PostMortem {
        bool destroy;
        std::uint64_t experienceAward = 0;
        std::function<void(Entity)> onDeath = [](Entity){};
    };

    struct DamageSource {
        Combat::DamageEffect effect;
        std::vector<Geometry::LocalBox> volumes;
        Combat::HitPolicy policy{};
        Particles::EffectRef hitParticles = nullptr;

        std::unordered_map<Entity, double> lastHitTimes{};
        std::uint64_t totalHits = 0;

        [[nodiscard]] bool hasReachedHitLimit() const;
        [[nodiscard]] bool canHitTarget(Entity target, double gameTime) const;
        void recordHit(Entity target, double gameTime);
    };

    struct HurtRegion {
        Geometry::LocalBox box;
        float damageMultiplier = 1.0f;

        int priority = 0; // TODO
    };

    struct HurtRegions {
        Combat::DamageLayer layer;
        std::vector<HurtRegion> regions;
    };

    struct DestroyOnHit {};

    struct DamageSound {
        SoundResource* sound;
    };
}

#endif //SHAPESPACE_COMBAT_COMPONENTS_H
