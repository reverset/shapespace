#include "powerups.h"

#include <array>
#include <entt/entity/entity.hpp>

#include "assetstore.h"
#include "blahaj.h"
#include "engine/resource.h"
#include "engine/timer.h"
#include "healthregen.h"
#include "popupText.h"
#include "powerups/mrpower.h"
#include "powerups/powerupSelect.h"
#include "resistance.h"
#include "strength.h"
#include "engine/ECS.h"
#include "engine/randomGen.h"
#include "engine/standardcomponents.h"
#include "engine/universe.h"
#include "player.h"
#include "squiggy.h"

namespace {
    constexpr float SPACESTATION_TRIGGER_DISTANCE = 30;
    constexpr float SPACESTATION_TRIGGER_DISTANCE_SQ = SPACESTATION_TRIGGER_DISTANCE * SPACESTATION_TRIGGER_DISTANCE;

    constexpr float SPACESTATION_ANGULAR_VEL = PI / 2;

    template<typename T>
    std::unique_ptr<Powerups::Powerup> make() {
        return std::make_unique<T>();
    }

    constexpr std::array<Powerups::PowerupFactory, 6> CATALOG = {
        make<PowerupDB::HealthRegeneration>,
        make<PowerupDB::Resistance>,
        make<PowerupDB::Strength>,
        make<PowerupDB::BlahajPowerup>,
        make<PowerupDB::SquiggyPowerup>,
        make<PowerupDB::MrPower>,
    };
}

std::span<const Powerups::PowerupFactory> Powerups::catalog() {
    return CATALOG;
}

std::vector<std::size_t> Powerups::available(const Entity owner) {
    std::vector<std::size_t> result;
    if (!Universe::isValid(owner)) return result;
    const auto* inv = ECS::registry.try_get<PowerupInventory>(owner);
    if (inv == nullptr) return result;

    for (std::size_t i = 0; i < CATALOG.size(); ++i) {
        if (!owns(*inv, CATALOG[i]()->name())) result.push_back(i);
    }
    return result;
}

void Powerups::grant(const Entity owner, std::unique_ptr<Powerup> powerup) {
    if (!Universe::isValid(owner)) return;
    auto* inv = ECS::registry.try_get<PowerupInventory>(owner);
    if (inv == nullptr || owns(*inv, powerup->name())) return;

    inv->powerups.push_back(std::move(powerup));
    inv->powerups.back()->onAddPre(owner);
}

void Powerups::Powerup::onAddPre(const Entity owner) {
    recomputeStats(owner);
    onAdd(owner);
}

namespace EntityDB {
    Entity spacestation(const Vec2 position, const Vec2 velocity) {
        auto* tex = AssetStore::getSpaceStation();

        return Universe::makeEntity(
            NamedEntity("Spacestation"),
            SpacestationComponent{},
            Sprite(tex),
            RenderLayer(10),
            Transform2d(position, RandomGen::randomFloat(0, GameUtil::TAU), 0.5),
            Velocity(velocity, SPACESTATION_ANGULAR_VEL * (RandomGen::randomBool() ? 1 : -1)),
            Transient(Duration::ofSeconds(120))
        );
    }
}

namespace PowerupSystems {
    void processSpacestation(const entt::view<With<EntityDB::SpacestationComponent, const Transform2d>>& stations) {
        const auto pentity = ECS::registry.view<Player>().front();
        if (pentity == entt::null) return;
        const auto* ptrans = ECS::registry.try_get<Transform2d>(pentity);
        if (!ptrans) return;

        for (auto [entity, trans] : stations.each()) {
            const auto distance = trans.position.distanceSquared(ptrans->position);
            if (distance < SPACESTATION_TRIGGER_DISTANCE_SQ) {
                Universe::queueDestroy(entity);


                const Entity player = ECS::registry.view<Player, Powerups::PowerupInventory>().front();

                if (player != entt::null) {
                    if (Powerups::available(player).empty()) {
                        Universe::defer([p_pos = ptrans->position] {
                            EntityDB::popupText("All powerups unlocked!", FontConfig(AssetStore::getJetbrainsMonoRegular(), 24, 1, true), p_pos);
                        });
                    } else {
                        if (player != entt::null) PowerupSelect::open(player);
                    }
                }

            }
        }
    }

    void processPowerups(const entt::view<With<Powerups::PowerupInventory>>& view) {
        for (auto [entity, inv] : view.each()) {
            for (const auto& powerup : inv.powerups) {
                powerup->tick(entity, Universe::getScaledDeltaTime());
            }
        }
    }

    void registerAll() {
        Universe::onUpdate
            .registerSystem<Powerups::PowerupInventory>(processPowerups)
            .registerSystem<Blahaj::Blahaj, Transform2d, Velocity, Sprite>(processBlahaj)
            .registerSystem<Squiggy::Squiggy, Transform2d, Velocity, Sprite>(processSquiggy)
            .registerSystem<EntityDB::SpacestationComponent, const Transform2d>(processSpacestation);
    }
}
