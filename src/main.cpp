
#include "assetstore.h"
#include "engine/standardcomponents.h"
#include "engine/universe.h"

struct Player {

};

static void playerTick(const Entity, Transform2d& trans) {
    const auto input = Universe::getInputManager();
    trans.position += input->testVec2Bind(KeyboardAndMouse, "move") * (100.0f * Universe::getScaledDeltaTime());

    if (IsMouseButtonPressed(0)) {
        Universe::defer([pos = trans.position] {
            const auto res = AssetStore::getBlankTexture();

            const auto mousePos = Universe::getMouseWorldPosition();
            const auto vel = pos.directionTo(mousePos, 100);

            Universe::makeEntity(
                Sprite(res),
                RenderLayer(0),
                Velocity(vel),
                Transform2d(pos),
                Transient(Duration::ofSeconds(3))
            );
        });
    }

}

// only one player so no need to use to iterator mode
// inline void playerTick(entt::view<With<const Player, Transform2d>> p) {
//     p.each([](Transform2d& trans) {
//         const auto input = Universe::getInputManager();
//         trans.position += input->testVec2Bind(KeyboardAndMouse, "move") * (100.0f * Universe::getScaledDeltaTime());
//     });
// }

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

        AssetStore::init();

        Universe::onLateUpdate
            .registerSystemNoView<Velocity, Transform2d>(StandardComponentSystems::applyVelocity);

        Universe::onUpdate
            .registerSystemNoView<Player, Transform2d>(playerTick);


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
