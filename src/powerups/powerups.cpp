#include "powerups.h"

#include "assetstore.h"
#include "blahaj.h"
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
            Velocity(velocity, SPACESTATION_ANGULAR_VEL * (RandomGen::randomBool() ? 1 : -1))
        );
    }
}

namespace PowerupSystems {
    void processSpacestation(const entt::view<With<EntityDB::SpacestationComponent, const Transform2d>>& stations) {
        const auto pentity = ECS::registry.view<Player>().front();
        if (!Universe::isValid(pentity)) return;
        const auto* ptrans = ECS::registry.try_get<Transform2d>(pentity);
        if (!ptrans) return;

        for (auto [entity, trans] : stations.each()) {
            const auto distance = trans.position.distanceSquared(ptrans->position);
            if (distance < SPACESTATION_TRIGGER_DISTANCE_SQ) {
                Universe::queueDestroy(entity);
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
