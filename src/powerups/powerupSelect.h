#ifndef SHAPESPACE_POWERUPSELECT_H
#define SHAPESPACE_POWERUPSELECT_H

#include <cstddef>
#include <string>
#include <vector>

#include "engine/ECS.h"
#include "ui/ui.h"

namespace PowerupSelect {
    struct Slot {
        std::size_t start = 0;
        std::size_t ticks = 0;
        float duration = 1.0f;
        float elapsed = 0.0f;

        std::size_t lastStep = 0;
        float flash = 0.0f;
        float settlePop = 0.0f;

        [[nodiscard]] bool settled() const { return elapsed >= duration; }
        [[nodiscard]] std::size_t step() const;
        [[nodiscard]] std::size_t shown(std::size_t choiceCount) const { return (start + step()) % choiceCount; }
    };

    struct PowerupSelectMenu {
        Entity owner = entt::null;
        double resumeTimeScale = 1.0;
        bool closing = false;
        float openness = 0.0f;

        std::vector<std::size_t> choices;
        std::vector<std::string> names;
        std::vector<std::string> descriptions;
        std::vector<Slot> slots;

        UI::Input input;
    };

    [[nodiscard]] bool isOpen();

    void open(Entity owner);
    void close();
}

namespace PowerupSelectSystems {
    void registerAll();
}

#endif //SHAPESPACE_POWERUPSELECT_H
