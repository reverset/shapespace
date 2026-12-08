#ifndef SHAPESPACE_TITLESCREEN_H
#define SHAPESPACE_TITLESCREEN_H

#include "engine/ECS.h"

namespace Scenes {
    enum class TitleScreen {
        Home,
        Credits,
        Settings,
    };

    struct Settings {
        bool cameraShake;
        bool vsync;
        bool fps;
    };

    struct TitleScene {
        float logoScale = 1.0f;
        TitleScreen screen = TitleScreen::Home;
        Settings settings;

        TitleScene();
    };

    void titleScreen();

    [[nodiscard]] bool isOnTitleScreen();
}

namespace SceneSystems {
    void drawTitleScreen(Entity, Scenes::TitleScene& scene);
}

#endif //SHAPESPACE_TITLESCREEN_H
