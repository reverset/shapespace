#include "stats.h"

#include "entities.h"
#include "popupText.h"
#include "engine/standardcomponents.h"

namespace CombatSystems {
    void processCombatStats(const entt::view<With<Combat::CombatStats, Components::Health>>& view) {
        for (auto [entity, stats, health] : view.each()) {
            if (stats.healTimer.hasElapsedAdvance()) {
                if (!health.isMaxHealth()) {
                    health.applyHealing(std::round(stats.regenPerSec));

                    if (const auto* trans = ECSLayer::registry.try_get<Transform2d>(entity)) {
                        Universe::defer([healing = stats.regenPerSec, pos = trans->position] {
                            EntityDB::popupText(
                                std::format("+{}", healing),
                                FontConfig(AssetStore::getJetbrainsMonoRegular(), 16, 1, true),
                                pos,
                                GREEN,
                                UtiltiyEntities::PopupStyle::Pop
                            );
                        });
                    }
                }
            }
        }
    }
}
