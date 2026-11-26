#ifndef SHAPESPACE_INVENTORY_H
#define SHAPESPACE_INVENTORY_H

#include <raylib.h>

#include "engine/ecslayer.h"
#include "engine/vec.h"
#include "ui/ui.h"

namespace Inventory {
    struct InventoryMenu {
        Entity owner;
        double resumeTimeScale = 1.0;
        bool closing = false;

        float openness = 0.0f;
        Vec2 tilt = Vec2::zero();

        Matrix transform{}; // for the panel space
        UI::Input input;
    };

    [[nodiscard]] bool isOpen();
    void open(Entity owner);
    void close();
}

namespace InventorySystems {
    void registerAll();
}

#endif //SHAPESPACE_INVENTORY_H
