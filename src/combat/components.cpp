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
}
