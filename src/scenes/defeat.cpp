#include "defeat.h"

#include "assetstore.h"
#include "engine/screenspace.h"
#include "engine/universe.h"

namespace Scenes {

    Entity defeat() {
        return Universe::makeEntity(
            DefeatScene{
                .font = FontConfig(AssetStore::getJetbrainsMonoRegular(), 36, 1, true),
                .revealText = Tween(Duration::ofSeconds(2.0f), Tweeners::typewriter("defeat"), false),
            }
        );
    }
}

namespace SceneSystems {
    void drawDefeatScreen(const Entity, Scenes::DefeatScene& scene) {
        if (!scene.revealText.hasStarted()) scene.revealText.start();

        scene.font.render(scene.revealText.calculate()->c_str(), VirtualScreenSpace::percentFromTL(Vec2(0.5, 0.5)), WHITE);
    }
}
