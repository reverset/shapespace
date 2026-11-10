#ifndef SHAPESPACE_RESOLVE_H
#define SHAPESPACE_RESOLVE_H

#include "components.h"
#include "types.h"
#include "engine/universe.h"

namespace Combat {
    DamageResult resolve(const DamageRequest& req) {
        if (auto* targetHealth = ECSLayer::registry.try_get<Components::Health>(req.target)) {
            if (targetHealth->isDead()) return DamageResult{ .request = req, .valid = false };

            if (targetHealth->isImpervious()) {
                // TODO impervious indicator

                DamageRequest desired = req;
                desired.info.setDamage(0);
                return DamageResult { .request = desired, .valid = true };
            }

            targetHealth->applyDamage(req.info.damage);
            bool fatal = false;
            if (targetHealth->isDead()) fatal = true;

            return DamageResult{ .request = req, .valid = true, .fatal = fatal };
        }

        return { .request = req, .valid = false };
    }
}

namespace CombatSystems {
    inline void checkHitAndHurtOverlap(const entt::view<With<const Components::DamageSource, const Transform2d>>& sources) {
        const auto hurtables = ECSLayer::registry.view<Components::Health, const Components::HurtRegions, const Transform2d>();

        // lol thats alot of loops
        for (auto [sourceEntity, source, trans] : sources.each()) {
            for (auto [victimEntity, health, regions, otherTrans] : hurtables.each()) {
                for (auto& volume : source.volumes) {
                    for (size_t i = 0; auto& region : regions.regions) {
                        if (volume.overlaps(trans.position, region.box, otherTrans.position)) {
                            auto desiredEffect = source.effect;
                            desiredEffect.damage *= region.damageMultiplier;

                            const auto resolution = Combat::resolve(Combat::DamageRequest{
                                .source = sourceEntity,
                                .instigator = source.effect.instigator,
                                .target = victimEntity,
                                .info = desiredEffect,
                                .hitRegion = i,
                            });

                            if (resolution.valid && ECSLayer::registry.all_of<Components::DestroyOnHit>(sourceEntity)) {
                                Universe::queueDestroy(sourceEntity);
                                // TODO count the bullet as 'consumed' to avoid more hits
                            }

                            Logging::log("HIT!!");
                        }
                    }
                }
            }
        }
    }

    inline void registerAll() {
        Universe::onLateUpdate
            .registerSystem<Components::DamageSource, Transform2d>(checkHitAndHurtOverlap);
    }
}

#endif //SHAPESPACE_RESOLVE_H
