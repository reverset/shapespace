#include "blahaj.h"

#include <optional>

#include "assetstore.h"
#include "engine/standardcomponents.h"
#include "entities.h"
#include "enemies/enemies.h"

namespace {
    constexpr float OK_DIST_FROM_OWNER = 100;
    constexpr float OK_DIST_FROM_OWNER_SQ = OK_DIST_FROM_OWNER * OK_DIST_FROM_OWNER;

    constexpr float ATTACK_DIST = 300;
    constexpr float ATTACK_DIST_SQ = ATTACK_DIST * ATTACK_DIST;

    constexpr float CIRCLE_RANGE = 50;

    constexpr float SPEED = 200;
    constexpr float ACCEL = 120;

    void flipSprite(Sprite& sprite, const Velocity& velocity) {
        sprite.flipped_h = velocity.linear.x > 0;
    }

    void moveBlahaj(const Vec2 pos, Vec2& vel, const Vec2 ownerPos) {
        const auto desiredPos = ownerPos + Vec2::fromAngle(static_cast<float>(Universe::getGameTime()), CIRCLE_RANGE);
        const auto dir = pos.directionTo(desiredPos, SPEED);
        vel = vel.moveTowards(dir, Universe::getScaledDeltaTime() * ACCEL);
    }

    void attackNearest(const Vec2 pos, const Blahaj::Blahaj& blahaj) {
        auto enemy = Enemies::findClosestEnemy(pos);

        if (enemy.has_value()) {
            auto [_, closestPos] = *enemy;

            if (pos.distanceSquared(closestPos) < ATTACK_DIST_SQ) {
                const auto dir = pos.directionTo(closestPos, 800);
                Universe::defer([pos, owner = blahaj.owner, dir, level = blahaj.level] {
                    // TODO
                    EntityDB::bullet(Combat::DamageEffect(
                        15 * level, Combat::DamageKind::Regular,
                        Combat::DamageLayer::Enemy, owner, SKYBLUE), pos, dir);
                });
            }
        }
    }

    void rotateSprite(float& angle, const Vec2 vel, const Sprite& sprite) {
        const float dy = vel.y / 200 * (sprite.flipped_h ? 1.0f : -1.0f);
        angle = dy;
    }
}

namespace PowerupDB {
    void BlahajPowerup::onAdd(const Entity owner) {
        if (const auto* trans = ECS::registry.try_get<Transform2d>(owner)) {
            Universe::defer([pos = trans->position, owner, self = this] {
                const auto e = EntityDB::blahaj(pos, owner);

                const auto* inv = ECS::registry.try_get<Powerups::PowerupInventory>(owner);
                if (!inv) return;

                for (const auto& p : inv->powerups) {
                    if (p.get() == self) { // must confirm `self` is still valid
                        self->blahaj = e;
                    }
                }
            });
        }
    }

    void BlahajPowerup::onLevelChanged(const Entity owner) {
        if (!Universe::isValid(blahaj)) return;
        auto* blah = ECS::registry.try_get<Blahaj::Blahaj>(blahaj);
        if (!blah) return;

        blah->level = level;
    }
}

namespace PowerupSystems {
    void processBlahaj(const entt::view<With<Blahaj::Blahaj, Transform2d, Velocity, Sprite>>& blahajs) {
        for (auto [e, blahaj, trans, vel, sprite] : blahajs.each()) {
            if (!Universe::isValid(blahaj.owner)) continue;

            const auto* ownerTrans = ECS::registry.try_get<Transform2d>(blahaj.owner);
            if (!ownerTrans) continue;

            moveBlahaj(trans.position, vel.linear, ownerTrans->position);

            if (blahaj.shootDelay.hasElapsedAdvance()) {
                attackNearest(trans.position, blahaj);
            }

            flipSprite(sprite, vel);
            rotateSprite(trans.rotation, vel.linear, sprite);
        }
    }
}

namespace EntityDB {
    Entity blahaj(const Vec2 pos, const Entity owner) {
        return Universe::makeEntity(
            NamedEntity("blahaj"),
            Blahaj::Blahaj{ .owner = owner },
            Sprite(AssetStore::getBlahaj()).setScale(0.5),
            RenderLayer(20),
            Transform2d(pos),
            Velocity()
        );
    }
}
