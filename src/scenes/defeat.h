#ifndef SHAPESPACE_DEFEAT_H
#define SHAPESPACE_DEFEAT_H

#include "engine/anim.h"
#include "engine/ecslayer.h"
#include "engine/resource.h"

namespace Scenes {
    struct DefeatScene {
        FontConfig font;
        Tween<std::string> revealText;
    };

    Entity defeat();
}

namespace SceneSystems {
    void drawDefeatScreen(Entity, Scenes::DefeatScene& scene);
}

#endif //SHAPESPACE_DEFEAT_H
