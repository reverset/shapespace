#ifndef SHAPESPACE_RESOLVE_H
#define SHAPESPACE_RESOLVE_H

#include "components.h"
#include "types.h"
#include "engine/standardcomponents.h"
#include "engine/universe.h"

namespace Combat {
    inline DamageResult resolve(const DamageRequest& req) {
        if (auto* targetHealth = ECSLayer::registry.try_get<Components::Health>(req.target)) {
            if (targetHealth->isDead()) return DamageResult{ .request = req, .valid = false };

            if (targetHealth->isImpervious()) {
                if (const auto* sourceTrans = ECSLayer::registry.try_get<Transform2d>(req.source)) { // needs refactoring
                    Universe::defer([position = sourceTrans->position] {
                        EntityDB::popupText(
                            std::format("Impervious!"),
                            FontConfig(AssetStore::getJetbrainsMonoRegular(), 12, 0.4, true),
                            position, GOLD,
                            UtiltiyEntities::PopupStyle::Pop);
                    });
                }

                DamageRequest desired = req;
                desired.info.setDamage(0);
                return DamageResult { .request = desired, .valid = true };
            }

            targetHealth->applyDamage(req.info.damage);
            bool fatal = false;
            if (targetHealth->isDead()) fatal = true;

            if (const auto* sourceTrans = ECSLayer::registry.try_get<Transform2d>(req.source)) {
                Universe::defer([damage = req.info.damage, position = sourceTrans->position] {
                    const std::string bangs(RandomGen::random(0, 2), '!');

                    EntityDB::popupText(
                        std::format("{}{}", damage, bangs),
                        FontConfig(AssetStore::getJetbrainsMonoRegular(), 16, 2, true),
                        position, WHITE,
                        UtiltiyEntities::PopupStyle::Pop);
                });
            }

            return DamageResult{ .request = req, .valid = true, .fatal = fatal };
        }

        return { .request = req, .valid = false };
    }
}

namespace CombatSystems {
    inline bool applyFirstOverlappingHit(
        const Entity sourceEntity, const Components::DamageSource& source, const Vec2 sourcePosition,
        const Entity targetEntity, const Components::HurtRegions& hurtRegions, const Vec2 targetPosition
    ) {
        for (const auto& volume : source.volumes) {
            for (std::size_t i = 0; i < hurtRegions.regions.size(); ++i) {
                const auto& region = hurtRegions.regions[i];
                if (!volume.overlaps(sourcePosition, region.box, targetPosition)) continue;

                auto desiredEffect = source.effect;
                desiredEffect.damage *= region.damageMultiplier;

                const auto resolution = Combat::resolve(Combat::DamageRequest{
                    .source = sourceEntity,
                    .instigator = source.effect.instigator,
                    .target = targetEntity,
                    .info = desiredEffect,
                    .hitRegion = i,
                });

                if (resolution.valid) return true;
            }
        }

        return false;
    }

    inline void checkHitAndHurtOverlap(const entt::view<With<Components::DamageSource, const Transform2d>>& sources) {
        const auto hurtables = ECSLayer::registry.view<const Components::Health, const Components::HurtRegions, const Transform2d>();
        const auto gameTime = Universe::getGameTime();

        for (auto [sourceEntity, source, trans] : sources.each()) {
            if (source.hasReachedHitLimit()) continue;

            const bool destroyOnHit = ECSLayer::registry.all_of<Components::DestroyOnHit>(sourceEntity);
            for (auto [victimEntity, health, regions, otherTrans] : hurtables.each()) {
                if (regions.layer != source.effect.targetLayer || health.isDead()) continue;
                if (!source.canHitTarget(victimEntity, gameTime)) continue;
                if (!applyFirstOverlappingHit(sourceEntity, source, trans.position, victimEntity, regions, otherTrans.position)) continue;

                source.recordHit(victimEntity, gameTime);
                Logging::log("HIT!!");

                if (destroyOnHit) {
                    Universe::queueDestroy(sourceEntity);
                    break;
                }

                if (source.hasReachedHitLimit()) break;
            }
        }
    }

    inline void registerAll() {
        Universe::onLateUpdate
            .registerSystem<Components::DamageSource, const Transform2d>(checkHitAndHurtOverlap);
    }
}

#endif //SHAPESPACE_RESOLVE_H
