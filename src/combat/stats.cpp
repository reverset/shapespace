#include "stats.h"

#include "assetstore.h"
#include "popupText.h"
#include "engine/standardcomponents.h"

namespace CombatSystems {
    void processCombatStats(const entt::view<With<Combat::CombatStats, Components::Health>>& view) {
        for (auto [entity, stats, health] : view.each()) {
            if (stats.healTimer.hasElapsedAdvance()) {
                if (!health.isMaxHealth() && stats.regenPerSec > 0) {
                    const auto healed = static_cast<std::uint64_t>(std::round(stats.regenPerSec));
                    health.applyHealing(healed);

                    if (const auto* trans = ECS::registry.try_get<Transform2d>(entity)) {
                        Universe::defer([healed, pos = trans->position] {
                            EntityDB::popupText(
                                std::format("+{}", healed),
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
