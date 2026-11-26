#include "defeat.h"

#include "assetstore.h"
#include "gameScene.h"
#include "engine/screenspace.h"
#include "engine/universe.h"

namespace Scenes {

    Entity defeat() {
        return Universe::makeEntity(
            DefeatScene{
                .font = FontConfig(AssetStore::getJetbrainsMonoRegular(), 48, 1, true),
                .revealText = Tween(Duration::ofSeconds(2.0f), Tweeners::typewriter("defeat"), false),
            }
        );
    }
}

namespace SceneSystems {
    void drawDefeatScreen(const Entity, Scenes::DefeatScene& scene) {
        if (!scene.revealText.hasStarted()) scene.revealText.start();

        if (IsKeyDown(KEY_R)) {
            Universe::defer([] {
                Scenes::gameScene();
            });
        }

        scene.font.render(scene.revealText.calculate()->c_str(), VirtualScreenSpace::percentFromTL(Vec2(0.5, 0.5)), WHITE);
    }
}
