#include "squiggy.h"

#include "assetstore.h"
#include "engine/standardcomponents.h"
#include "entities.h"
#include "powerups.h"
#include "combat/projectiles/boltbullet.h"
#include "enemies/enemies.h"

namespace {
    constexpr float OWNER_DIST = 75;

    constexpr float SPEED = 300;
    constexpr float ACCEL = 1;

    void attackNearest(Squiggy::Squiggy& squig, const Vec2 pos) {
        const auto enemy = Enemies::findClosestEnemy(pos);

        if (enemy.has_value()) {
            if (!squig.shootDelay.hasElapsedAdvance()) return;

            const auto [_, enemyPos] = *enemy;

            const auto bulletVel = pos.directionTo(enemyPos, 800);

            Universe::defer([bulletVel, owner = squig.owner, pos] {
                constexpr std::size_t count = 4;
                constexpr float spread = PI / 6;

                for (std::size_t i = 0; i < count; i++) {
                    const auto angle = GameUtil::angleSpread(count, spread, i);

                    const auto vel = bulletVel.rotate(angle);

                    EntityDB::boltbullet(
                        Combat::DamageEffect(4, Combat::DamageKind::Regular, Combat::DamageLayer::Enemy, owner, GOLD),
                        pos, vel
                    );
                }
            });
        }
    }

    void followOwner(Squiggy::Squiggy& squig, const Vec2 pos, Vec2& vel, const Vec2 ownerPos) {
        if (squig.targetSwitchDelay.hasElapsedAdvance()) {
            squig.target = ownerPos + Vec2::randomDirection(OWNER_DIST);
        }

        const auto direction = pos.directionTo(squig.target, SPEED);
        vel = vel.lerp(direction, ACCEL * Universe::getScaledDeltaTime());
    }
}

namespace PowerupDB {
    void SquiggyPowerup::onLevelChanged(const Entity owner) {
    }

    void SquiggyPowerup::onAdd(const Entity owner) {
        if (const auto* trans = ECS::registry.try_get<Transform2d>(owner)) {
            Universe::defer([pos = trans->position, owner, self = this] {
                const auto e = EntityDB::squiggy(pos, owner);

                const auto* inv = ECS::registry.try_get<Powerups::PowerupInventory>(owner);
                if (!inv) return;

                for (const auto& p : inv->powerups) {
                    if (p.get() == self) {
                        self->squiggy = e;
                    }
                }
            });
        }
    }
}

namespace EntityDB {
    Entity squiggy(const Vec2 pos, const Entity owner) {
        return Universe::makeEntity(
            NamedEntity("Squiggy"),
            Squiggy::Squiggy{ .owner = owner },
            Sprite(AssetStore::getSquiggy()).setScale(0.5),
            RenderLayer(19),
            Transform2d(pos),
            Velocity()
        );
    }
}

namespace PowerupSystems {
    void processSquiggy(const entt::view<With<Squiggy::Squiggy, Transform2d, Velocity, Sprite>>& squiggies) {
        for (auto [entity, squig, trans, vel, sprite] : squiggies.each()) {
            const auto* ownerTrans = ECS::registry.try_get<Transform2d>(squig.owner);

            if (ownerTrans) followOwner(squig, trans.position, vel.linear, ownerTrans->position);

            attackNearest(squig, trans.position);
        }
    }
}
