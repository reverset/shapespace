#include "defeat.h"

#include "assetstore.h"
#include "gameScene.h"
#include "engine/screenspace.h"
#include "engine/universe.h"
#include "ui/ui.h"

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
    namespace {
        constexpr Duration UNTIL_PAUSE = Duration::ofSeconds(2);
    }

    void drawDefeatScreen(const Entity, Scenes::DefeatScene& scene) {
        if (!scene.revealText.hasStarted()) scene.revealText.start();

        const UI::Input input {
            .mouse = VirtualScreenSpace::getMouse(),
            .pressed = IsMouseButtonPressed(0),
            .down = IsMouseButtonDown(0),
        };

        const auto dt = GetFrameTime();
        scene.slowness = GameUtil::moveTowards(scene.slowness, 1.0f, dt / UNTIL_PAUSE.toSeconds<float>());
        Universe::setTimeScale(1 - scene.slowness);

        const UI::Context ui{.input = input, .font = AssetStore::getJetbrainsMonoRegular()};

        const Rectangle background = {
            .x = 0, .y = VirtualScreenSpace::center().y - 50,
            .width = VirtualScreenSpace::getWidth() * scene.slowness, .height = 100
        };

        DrawRectangleRec(background, Fade(BLACK, 0.8));
        UI::text(ui, scene.revealText.calculate()->c_str(), VirtualScreenSpace::center(), 48, WHITE, UI::Align::Center);

        const auto buttonY = GameUtil::lerp(500.0f, VirtualScreenSpace::center().y + 100, scene.slowness);
        const Rectangle restartButton = UI::centeredRect({ .x = VirtualScreenSpace::center().x, .y = buttonY, .width = 100, .height = 30 });

        if (IsKeyDown(KEY_ENTER) || UI::button(ui, restartButton, "restart", 18)) {
            Universe::defer([] {
                Scenes::gameScene();
            });
        }
    }
}
