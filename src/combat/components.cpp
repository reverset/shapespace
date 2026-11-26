#include "combat/components.h"

#include "engine/assert.h"
#include "engine/util.h"

namespace Components {
    Health::Health(const uint32_t maxHealth) : health(maxHealth), maxHealth(maxHealth) {
        ASSERT(maxHealth != 0, "Max health cannot be 0.");
    }

    void Health::applyDamage(const uint32_t damage) {
        if (!alive) return;

        health = GameUtil::saturatingSub(health, damage);
        if (health == 0) alive = false;
    }

    void Health::applyHealing(const uint32_t healing) {
        if (!alive) return;

        health = std::min(health + healing, maxHealth);
    }

    bool DamageSource::hasReachedHitLimit() const {
        return policy.maxHits && totalHits >= *policy.maxHits;
    }

    bool DamageSource::canHitTarget(const Entity target, const double gameTime) const {
        const auto lastHit = lastHitTimes.find(target);
        if (lastHit == lastHitTimes.end()) return true;

        return policy.mode == Combat::HitMode::RepeatAfterInterval
            && gameTime >= lastHit->second + policy.interval.toSeconds<float>();
    }

    void DamageSource::recordHit(const Entity target, const double gameTime) {
        lastHitTimes.insert_or_assign(target, gameTime);
        ++totalHits;
    }
}
