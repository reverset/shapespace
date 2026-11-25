#include "scenes.h"

#include "defeat.h"
#include "engine/universe.h"

namespace SceneSystems {
    void registerAll() {
        Universe::onRenderUi
            .registerSystemNoView<Scenes::DefeatScene>(drawDefeatScreen);
    }
}
