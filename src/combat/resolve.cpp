
#include "resolve.h"

#include "entities.h"
#include "events.h"
#include "GameSpawner.h"
#include "popupText.h"
#include "spawners.h"
#include "stats.h"
#include "engine/universe.h"
#include "powerups/powerups.h"

namespace Combat {

    // this function needs cleanup
    DamageResult resolve(const DamageRequest& req) {
        if (auto* targetHealth = ECSLayer::registry.try_get<Components::Health>(req.target)) {
            if (targetHealth->isDead()) return DamageResult{ .request = req, .valid = false };

            if (targetHealth->isImpervious()) {
                if (const auto* sourceTrans = ECSLayer::registry.try_get<Transform2d>(req.source)) { // needs refactoring
                    Universe::defer([position = sourceTrans->position] {
                        EntityDB::popupText(
                            std::format("Impervious!"),
                            FontConfig(AssetStore::getJetbrainsMonoRegular(), 6, 0.2, true),
                            position, GOLD,
                            UtiltiyEntities::PopupStyle::Pop);
                    });
                }

                DamageRequest desired = req;
                desired.info.setDamage(0);
                return DamageResult { .request = desired, .valid = true };
            }

            // hit!
            auto dmg = req.info.damage;
            if (Universe::isValid(req.instigator)) {
                if (const auto* atk = ECSLayer::registry.try_get<CombatStats>(req.instigator)) {
                    dmg = static_cast<Amount>(std::round(dmg * atk->damageMult));
                }
            }

            if (const auto* def = ECSLayer::registry.try_get<CombatStats>(req.target)) {
                dmg = static_cast<Amount>(std::round(dmg * def->damageTakenMult));
            }

            if (const auto* sound = ECSLayer::registry.try_get<Components::DamageSound>(req.target)) {
                sound->sound->play();
            }

            targetHealth->applyDamage(dmg); // TODO update request with updated damage so return result is accurate

            bool fatal = false;
            if (targetHealth->isDead()) {
                if (const auto* post = ECSLayer::registry.try_get<Components::PostMortem>(req.target)) {
                    post->onDeath(req.target);
                    if (post->destroy) {
                        Universe::queueDestroy(req.target);
                    }

                    if (post->experienceAward > 0) {
                        if (auto* exp = ECSLayer::registry.try_get<Powerups::ExperienceTracker>(req.instigator)) {
                            exp->experience += post->experienceAward;
                        }
                    }
                }

                fatal = true;
            };

            if (const auto* sourceTrans = ECSLayer::registry.try_get<Transform2d>(req.source)) {
                // particles
                if (const auto* dmgSource = ECSLayer::registry.try_get<Components::DamageSource>(req.source)) {
                    if (dmgSource->hitParticles != nullptr) {
                        Particles::play(dmgSource->hitParticles, sourceTrans->position, { .rotation = sourceTrans->rotation });
                    }
                }

                // damage indicator
                Universe::defer([damage = dmg, position = sourceTrans->position, color = req.info.colorOverride.value_or(WHITE)] {
                    const std::string bangs(RandomGen::random(0, 2), '!');

                    EntityDB::popupText(
                        std::format("{}{}", damage, bangs),
                        FontConfig(AssetStore::getJetbrainsMonoRegular(), 8, 1, true),
                        position, color,
                        UtiltiyEntities::PopupStyle::Pop);
                });
            }

            const auto res = DamageResult{ .request = req, .valid = true, .fatal = fatal };
            DamageEvent evt{ .result = res };
            evt.send();

            return res;
        }

        return { .request = req, .valid = false };
    }
}

namespace CombatSystems {
    bool applyFirstOverlappingHit(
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

    void checkHitAndHurtOverlap(const entt::view<With<Components::DamageSource, const Transform2d>>& sources) {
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

                if (destroyOnHit) {
                    Universe::queueDestroy(sourceEntity);
                    break;
                }

                if (source.hasReachedHitLimit()) break;
            }
        }
    }

    void registerAll() {
        Universe::onLateUpdate
            .registerSystem<Components::DamageSource, const Transform2d>(checkHitAndHurtOverlap);

        Universe::onUpdate
        .registerSystem<Combat::StandardSpawner>(processStandardSpawner)
            .registerSystem<Combat::GameSpawner>(processGameSpawner);

        Universe::onUpdate
            .registerSystem<Combat::CombatStats, Components::Health>(processCombatStats);
    }
}
