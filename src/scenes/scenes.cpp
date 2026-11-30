#include "scenes.h"

#include "defeat.h"
#include "titleScreen.h"
#include "engine/universe.h"

namespace SceneSystems {
    void registerAll() {
        Universe::onRenderUi
            .registerSystemNoView<Scenes::DefeatScene>(drawDefeatScreen)
            .registerSystemNoView<Scenes::TitleScene>(drawTitleScreen);
    }
}
