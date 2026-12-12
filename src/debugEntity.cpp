
#include "debugEntity.h"
#include "engine/ECS.h"
#include "engine/logging.h"
#include "engine/standardcomponents.h"
#include "engine/universe.h"
#include "player.h"
#include "powerups/powerups.h"
#include "powerups/powerupSelect.h"
#include <cstddef>
#include <format>
#include <optional>
#include <raylib.h>

namespace {
    std::optional<std::string> getTransformation(const Entity e) {
        if (const auto* trans = ECS::registry.try_get<Transform2d>(e)) {
            return std::format("(pos: x = {:.2f}, y = {:.2f}) (rot: {:.2f}) (scale: {:.2f})",
                trans->position.x, trans->position.y,
                trans->rotation,
                trans->scale);
        }

        return std::nullopt;
    }

    const std::string& getName(const Entity e) {
        if (const auto* name = ECS::registry.try_get<NamedEntity>(e)) {
            return name->name;
        }

        static std::string unnamed = "<unnamed>";
        return unnamed;
    }

    void debugTick() {
        if (IsKeyPressed(KEY_BACKSLASH)) {
            Logging::log("\n\n=== DEBUG ENTITY DUMP ===");

            std::size_t i = 0;
            for (auto entity : ECS::registry.view<Entity>()) {
                Logging::log("entity: {} {}", i, getName(entity));
                if (const auto trans = getTransformation(entity)) {
                    Logging::log("\t{}", *trans);
                }

                i += 1;
            }
        }
    }
}

namespace DebugEntity {
    void registerAll() {
        Universe::onUpdate.registerCallable(debugTick);
    }
}
