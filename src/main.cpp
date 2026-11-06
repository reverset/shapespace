
#include "assetstore.h"
#include "entities.h"
#include "engine/standardcomponents.h"
#include "engine/universe.h"
#include "player.h"

void setupBinds() {
    // Universe::getInputManager()->bindBoolean("left", {
    //     .keyboard = [] { return IsKeyDown(KEY_A); },
    // });
    // Universe::getInputManager()->bindBoolean("right", {
    //     .keyboard = [] { return IsKeyDown(KEY_D); },
    // });
    // Universe::getInputManager()->bindBoolean("up", {
    //     .keyboard = [] { return IsKeyDown(KEY_W); },
    // });
    // Universe::getInputManager()->bindBoolean("down", {
    //     .keyboard = [] { return IsKeyDown(KEY_S); },
    // });
    Universe::getInputManager()->bindVector2("move", {
        .keyboard = [] {
            return Universe::getVectorInput(KEY_A, KEY_D, KEY_W, KEY_S);
        },
    });
}

int main() {

    Universe::init(640, 360, "Shape Space", [&] {
        setupBinds();

        RenderingSystems::registerAll();
        StandardComponentSystems::registerAll();
        PlayerSystems::registerAll();

        AssetStore::init();

        Universe::onLateUpdate
            .registerSystemNoView<Velocity, Transform2d>(StandardComponentSystems::applyVelocity);


        const auto resource = AssetStore::getBlankTexture();

        Universe::makeEntity(
            Sprite(resource),
            Player{},
            RenderLayer(0),
            Transform2d()
        );

    }, [] {});

    return 0;
}
