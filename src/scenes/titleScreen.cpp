#include "titleScreen.h"

#include "assetstore.h"
#include "gameScene.h"
#include "scenes.h"
#include "engine/screenspace.h"
#include "engine/standardcomponents.h"
#include "engine/universe.h"
#include "ui/ui.h"
#include <array>
#include <ranges>
#include <raylib.h>

namespace Scenes {
    TitleScene::TitleScene() {
        const bool cameraShake = Universe::isCameraShakeAllowed();
        this->settings = {
            .cameraShake = cameraShake,
            .vsync = IsWindowState(FLAG_VSYNC_HINT),
            .fps = Universe::isFpsVisible(),
        };
    }

    void titleScreen() {
        SceneUtils::resetWorld();

        StandardEntityPresets::makeBackground(AssetStore::getGalaxyBackgroundTexture(), 1.0f);
        Universe::makeEntity(TitleScene());
    }

    bool isOnTitleScreen() {
        return !ECS::registry.view<TitleScene>().empty();
    }
}

namespace SceneSystems {
    namespace {
        constexpr float LOGO_CENTER_Y = 0.5f;

        constexpr float BUTTON_WIDTH = 110.0f;
        constexpr float BUTTON_HEIGHT = 30.0f;
        constexpr float BUTTON_GAP = 40.0f;
        constexpr float BUTTON_BOTTOM_MARGIN = 0.12f;
        constexpr float BUTTON_TEXT_SIZE = 18.0f;

        constexpr float CREDITS_CENTER_Y = 0.2;

        constexpr float CREDITS_LEFT_X = 0.05;
        constexpr float CREDITS_RIGHT_X = 0.05;
        constexpr float CREDITS_START_Y = 0.3;
        constexpr float CREDITS_SPACING_Y = 0.1;

        constexpr float CREDITS_FONT_SIZE = 24;

        constexpr float LINE_PADDING = 20;
        constexpr float LINE_THICKNESS = 2;

        constexpr float TOGGLE_BUTTON_WIDTH = BUTTON_WIDTH * 0.5f;
        constexpr float SETTINGS_BUTTON_Y_START = 0.2;

        struct Credit {
            const char* name;
            const char* contribution;
        };

        constexpr std::array CREDITS = std::to_array<Credit>({
            { .name = "Sebastian", .contribution = "Programming & Game Design" },
            { .name = "Owen", .contribution = "Art" },
            { .name = "https://kenney.nl/", .contribution = "Public Domain Art & SFX" },
        });
    }

    static void drawHomeScreen(const UI::Context& ui, Scenes::TitleScene& scene) {
        const float width = VirtualScreenSpace::getWidth();
        const float height = VirtualScreenSpace::getHeight();

        AssetStore::getSplash()->render(Vec2(width * 0.5f, height * LOGO_CENTER_Y), 0.0f, scene.logoScale, WHITE);

        const float buttonY = height * (1.0f - BUTTON_BOTTOM_MARGIN);
        constexpr float spread = (BUTTON_WIDTH + BUTTON_GAP) * 0.5f;

        const Rectangle playButton = UI::centeredRect({ .x = width * 0.25f - spread, .y = buttonY, .width = BUTTON_WIDTH, .height = BUTTON_HEIGHT });
        const Rectangle creditsButton = UI::centeredRect({ .x = width * 0.25f + spread, .y = buttonY, .width = BUTTON_WIDTH, .height = BUTTON_HEIGHT });
        const Rectangle settingsButton = UI::centeredRect({ .x = width * 0.25f + spread * 3, .y = buttonY, .width = BUTTON_WIDTH, .height = BUTTON_HEIGHT });
        const Rectangle exitButton = UI::centeredRect({ .x = width * 0.25f + spread * 5, .y = buttonY, .width = BUTTON_WIDTH, .height = BUTTON_HEIGHT });

        if (UI::button(ui, playButton, "play", BUTTON_TEXT_SIZE)) {
            Universe::defer([] { Scenes::gameScene(); });
        }

        if (UI::button(ui, creditsButton, "credits", BUTTON_TEXT_SIZE)) {
            scene.screen = Scenes::TitleScreen::Credits;
        }

        if (UI::button(ui, settingsButton, "settings", BUTTON_TEXT_SIZE)) {
            scene.screen = Scenes::TitleScreen::Settings;
        }

        if (UI::button(ui, exitButton, "exit", BUTTON_TEXT_SIZE)) {
            Universe::requestShutdown();
        }
    }

    static void drawCredits(const UI::Context& ui, Scenes::TitleScene& scene) {
        const float width = VirtualScreenSpace::getWidth();
        const float height = VirtualScreenSpace::getHeight();

        UI::text(ui, "credits", Vec2(width * 0.5f, height * CREDITS_CENTER_Y), 48, WHITE, UI::Align::Center);

        // for (const auto [index, credit] : std::views::enumerate(CREDITS)) { // NOT SUPPORTED ON APPLE?????
        for (std::size_t index = 0; index < std::size(CREDITS); index++) {
            const auto credit = CREDITS[index];

            const auto nameLength = ui.font->measure(credit.name, CREDITS_FONT_SIZE, 1).x;
            const auto contLength = ui.font->measure(credit.contribution, CREDITS_FONT_SIZE, 1).x;

            const float y = height * (CREDITS_START_Y + index * CREDITS_SPACING_Y);

            UI::text(ui, credit.name, Vec2(width * CREDITS_LEFT_X, y), CREDITS_FONT_SIZE, WHITE);
            UI::text(ui, credit.contribution, Vec2(width * (1.0f - CREDITS_RIGHT_X), y), CREDITS_FONT_SIZE, WHITE, UI::Align::Right);

            DrawLineEx(Vec2(width * CREDITS_LEFT_X + nameLength + LINE_PADDING, y), Vec2(width * (1.0f - CREDITS_RIGHT_X) - contLength - LINE_PADDING, y), LINE_THICKNESS, WHITE);
        }

        UI::text(ui, "More attributions can be found under assets/ in the repository", Vec2(width * 0.5, height * (1.0 - BUTTON_BOTTOM_MARGIN) - 30), 16, WHITE, UI::Align::Center);

        const Rectangle homeButton = UI::centeredRect({ .x = width * 0.5f, .y = height * (1.0f - BUTTON_BOTTOM_MARGIN), .width = BUTTON_WIDTH, .height = BUTTON_HEIGHT });
        if (UI::button(ui, homeButton, "back", 24) || IsKeyPressed(KEY_ESCAPE)) {
            scene.screen = Scenes::TitleScreen::Home;
        }
    }

    static void drawSettings(const UI::Context& ui, Scenes::TitleScene& scene) {
        const float width = VirtualScreenSpace::getWidth();
        const float height = VirtualScreenSpace::getHeight();

        bool settingUpdated = false;

        // put this in a function
        const char* cameraShakeText = "Camera Shake";
        const float cameraShakeWidth = ui.font->measure(cameraShakeText, 24, 1).x;
        const Rectangle cameraShakeButton = { .x = width * 0.5f + 20, .y = height * SETTINGS_BUTTON_Y_START - BUTTON_HEIGHT * 0.5f, .width = TOGGLE_BUTTON_WIDTH, .height = BUTTON_HEIGHT };

        const char* vsyncText = "Vsync";
        const float vsyncWidth = ui.font->measure(vsyncText, 24, 1).x;
        const Rectangle vsyncButton = { .x = width * 0.5f + 20, .y = height * SETTINGS_BUTTON_Y_START - BUTTON_HEIGHT * 0.5f + 40, .width = TOGGLE_BUTTON_WIDTH, .height = BUTTON_HEIGHT };

        const char* fpsText = "Show FPS";
        const float fpsWidth = ui.font->measure(fpsText, 24, 1).x;
        const Rectangle fpsButton = { .x = width * 0.5f + 20, .y = height * SETTINGS_BUTTON_Y_START - BUTTON_HEIGHT * 0.5f + 80, .width = TOGGLE_BUTTON_WIDTH, .height = BUTTON_HEIGHT };

        UI::text(ui, cameraShakeText, Vec2(width * 0.5f, height * SETTINGS_BUTTON_Y_START), 24, WHITE, UI::Align::Right);
        settingUpdated |= UI::toggleButton(ui, cameraShakeButton, scene.settings.cameraShake);

        UI::text(ui, vsyncText, Vec2(width * 0.5f, height * SETTINGS_BUTTON_Y_START + 40), 24, WHITE, UI::Align::Right);
        settingUpdated |= UI::toggleButton(ui, vsyncButton, scene.settings.vsync);

        UI::text(ui, fpsText, Vec2(width * 0.5f, height * SETTINGS_BUTTON_Y_START + 80), 24, WHITE, UI::Align::Right);
        settingUpdated |= UI::toggleButton(ui, fpsButton, scene.settings.fps);

        const Rectangle homeButton = UI::centeredRect({ .x = width * 0.5f, .y = height * (1.0f - BUTTON_BOTTOM_MARGIN), .width = BUTTON_WIDTH, .height = BUTTON_HEIGHT });
        if (UI::button(ui, homeButton, "back", 24) || IsKeyPressed(KEY_ESCAPE)) {
            scene.screen = Scenes::TitleScreen::Home;
        }

        if (settingUpdated) {
            Universe::allowCameraShake(scene.settings.cameraShake);
            Universe::setVsync(scene.settings.vsync);
            Universe::setFpsVisible(scene.settings.fps);
        }
    }

    void drawTitleScreen(const Entity, Scenes::TitleScene& scene) {
        const UI::Input input {
            .mouse = VirtualScreenSpace::getMouse(),
            .pressed = IsMouseButtonPressed(MOUSE_BUTTON_LEFT),
            .down = IsMouseButtonDown(MOUSE_BUTTON_LEFT),
        };
        const UI::Context ui{ .input = input, .font = AssetStore::getJetbrainsMonoRegular() };

        switch (scene.screen) {
            case Scenes::TitleScreen::Home:
                drawHomeScreen(ui, scene);
                break;
            case Scenes::TitleScreen::Credits:
                drawCredits(ui, scene);
                break;
            case Scenes::TitleScreen::Settings:
                drawSettings(ui, scene);
                break;
        }
    }
}
