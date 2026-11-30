#include "pauseMenu.h"

#include "assetstore.h"
#include "engine/anim.h"
#include "engine/ECS.h"
#include "engine/screenspace.h"
#include "engine/universe.h"
#include "inventory/inventory.h"
#include "scenes/titleScreen.h"
#include "ui/ui.h"

namespace {
    Entity findMenu() {
        return ECS::registry.view<PauseMenu::PauseMenu>().front();
    }

    void pause(PauseMenu::PauseMenu& menu) {
        menu.resumeTimeScale = Universe::getTimeScale();
        Universe::setTimeScale(0.0f);
    }
}

namespace PauseMenu {
    bool isOpen() {
        const auto e = findMenu();
        return e != entt::null && !ECS::registry.get<PauseMenu>(e).closing;
    }

    void open() {
        if (const auto existing = findMenu(); existing != entt::null) {
            auto& menu = ECS::registry.get<PauseMenu>(existing);
            if (menu.closing) {
                menu.closing = false;
                pause(menu);
            }

            return;
        }

        if (Universe::isBusy()) {
            Universe::defer([] { open(); });
            return;
        }

        Inventory::close();

        auto menu = PauseMenu{};
        pause(menu);
        Universe::makeEntity(menu);
    }

    void close() {
        const Entity e = findMenu();
        if (e == entt::null) return;

        auto& menu = ECS::registry.get<PauseMenu>(e);
        if (menu.closing) return;

        menu.closing = true;
        Universe::setTimeScale(menu.resumeTimeScale);
    }
}

namespace PauseMenuSystems {
    namespace {
        constexpr float SLIDE_SECONDS = 0.25f;
        constexpr float PANEL_WIDTH = 200.0f;
        constexpr float PADDING = 24.0f;

        void handleToggle() {
            if (!Universe::getInputManager()->testBooleanBind(KeyboardAndMouse, "pause")) return;
            if (Scenes::isOnTitleScreen()) return;

            if (PauseMenu::isOpen()) {
                PauseMenu::close();
                return;
            }

            PauseMenu::open();
        }

        void updatePauseMenu(const Entity e, PauseMenu::PauseMenu& menu) {
            const float dt = GetFrameTime();

            menu.openness = GameUtil::moveTowards(menu.openness, menu.closing ? 0.0f : 1.0f, dt / SLIDE_SECONDS);
            if (menu.closing && menu.openness <= 0.0f) {
                Universe::queueDestroy(e);
                return;
            }

            menu.input = menu.closing ? UI::Input{} : UI::Input{
                .mouse = VirtualScreenSpace::getMouse(),
                .pressed = IsMouseButtonPressed(MOUSE_BUTTON_LEFT),
                .down = IsMouseButtonDown(MOUSE_BUTTON_LEFT),
            };
        }

        void drawPauseMenu(Entity, const PauseMenu::PauseMenu& menu) {
            const float t = GameUtil::clamp(menu.openness, 0.0f, 1.0f);
            const float slide = Anim::easeOutCubic(t);
            const float height = VirtualScreenSpace::getHeight();

            DrawRectangle(0, 0, static_cast<int>(VirtualScreenSpace::getWidth()), static_cast<int>(height), Fade(BLACK, 0.35f * t));

            const UI::Context ui{ .input = menu.input, .font = AssetStore::getJetbrainsMonoRegular() };
            const float left = -PANEL_WIDTH * (1.0f - slide);

            const Rectangle background = { .x = left, .y = 0, .width = PANEL_WIDTH, .height = height };
            DrawRectangleRec(background, Fade(BLACK, 0.8f));
            DrawLineEx(Vec2(left + PANEL_WIDTH, 0), Vec2(left + PANEL_WIDTH, height), 1.0f, ui.style.border);

            const float contentX = left + PADDING;
            constexpr float contentWidth = PANEL_WIDTH - PADDING * 2;
            const float titleY = height * 0.22f;

            UI::text(ui, "paused", Vec2(contentX, titleY), 28, ui.style.text);
            DrawLineEx(Vec2(contentX, titleY + 22), Vec2(contentX + contentWidth, titleY + 22), 1.0f, ui.style.border);

            const Rectangle homeButton = { .x = contentX, .y = titleY + 40, .width = contentWidth, .height = 30 };
            const Rectangle exitButton = { .x = contentX, .y = titleY + 40 + 30 + PADDING, .width = contentWidth, .height = 30 };

            if (UI::button(ui, homeButton, "home", 18)) {
                Universe::defer([] {
                    Scenes::titleScreen();
                });
            }

            if (UI::button(ui, exitButton, "exit", 18)) {
                Universe::requestShutdown();
            }
        }
    }

    void registerAll() {
        Universe::onUpdate
            .registerCallable(handleToggle)
            .registerSystemNoView<PauseMenu::PauseMenu>(updatePauseMenu);

        Universe::onRenderUi
            .registerSystemNoView<PauseMenu::PauseMenu>(drawPauseMenu);
    }
}
