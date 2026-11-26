#include "inventory.h"

#include <cmath>
#include <format>
#include <string>

#include <raymath.h>
#include <rlgl.h>

#include "assetstore.h"
#include "player.h"
#include "engine/universe.h"
#include "powerups/powerups.h"

namespace {
    constexpr float OPEN_SECONDS = 0.2f;
    constexpr float MAX_TILT = 4.0f * DEG2RAD;
    constexpr float TILT_FOLLOW = 10.0f;
    constexpr float FOVY = 45.0f;

    float easeOutBack(const float t) {
        constexpr float c1 = 1.70158f;
        constexpr float c3 = c1 + 1.0f;
        const float u = t - 1.0f;
        return 1.0f + c3 * u * u * u + c1 * u * u;
    }

    Vec2 renderSize() {
        return {static_cast<float>(Universe::getRenderResolutionWidth()), static_cast<float>(Universe::getRenderResolutionHeight())};
    }

    Vec2 panelSize() {
        return AssetStore::getInventoryPanelTexture()->getDimensions();
    }

    Camera3D panelCamera() {
        const float distance = renderSize().y * 0.5f / std::tan(FOVY * 0.5f * DEG2RAD) - 100;
        return {
            .position = {0.0f, 0.0f, distance},
            .target = {0.0f, 0.0f, 0.0f},
            .up = {0.0f, 1.0f, 0.0f},
            .fovy = FOVY,
            .projection = CAMERA_PERSPECTIVE,
        };
    }

    std::optional<Vec2> pickPanel(const Matrix& transform, const Vec2 mouse) {
        const Vec2 screen = renderSize();
        const Ray ray = GetScreenToWorldRayEx(mouse, panelCamera(), static_cast<int>(screen.x), static_cast<int>(screen.y));

        // fancy matrix math to convert mouse position to the panel space
        const Matrix toLocal = MatrixInvert(transform);
        const Vector3 origin = Vector3Transform(ray.position, toLocal);
        const Vector3 dir = Vector3Subtract(Vector3Transform(Vector3Add(ray.position, ray.direction), toLocal), origin);

        if (std::abs(dir.z) < 1e-6f) return std::nullopt;
        const float t = -origin.z / dir.z;
        if (t < 0.0f) return std::nullopt;

        const Vec2 size = panelSize();
        const Vec2 local(origin.x + dir.x * t + size.x * 0.5f, size.y * 0.5f - (origin.y + dir.y * t));

        if (local.x < 0.0f || local.y < 0.0f || local.x > size.x || local.y > size.y) return std::nullopt;
        return local;
    }

    Entity findMenu() {
        return ECSLayer::registry.view<Inventory::InventoryMenu>().front();
    }

    void pause(Inventory::InventoryMenu& menu) {
        menu.resumeTimeScale = Universe::getTimeScale();
        Universe::setTimeScale(0.0);
    }
}

namespace Inventory {
    bool isOpen() {
        const Entity e = findMenu();
        return e != entt::null && !ECSLayer::registry.get<InventoryMenu>(e).closing;
    }

    void open(const Entity owner) {
        if (const Entity existing = findMenu(); existing != entt::null) {
            auto& menu = ECSLayer::registry.get<InventoryMenu>(existing);
            if (menu.closing) {
                menu.closing = false;
                menu.owner = owner;
                pause(menu);
            }
            return;
        }

        if (Universe::isBusy()) {
            Universe::defer([owner] { open(owner); });
            return;
        }

        InventoryMenu menu{.owner = owner};
        pause(menu);
        Universe::makeEntity(menu);
    }

    void close() {
        const Entity e = findMenu();
        if (e == entt::null) return;

        auto& menu = ECSLayer::registry.get<InventoryMenu>(e);
        if (menu.closing) return;

        menu.closing = true;
        Universe::setTimeScale(menu.resumeTimeScale);
    }
}

namespace InventorySystems {
    namespace {
        void handleToggle() {
            if (!Universe::getInputManager()->testBooleanBind(KeyboardAndMouse, "inventory")) return;

            if (Inventory::isOpen()) {
                Inventory::close();
                return;
            }

            const Entity player = ECSLayer::registry.view<Player, Powerups::PowerupInventory>().front();
            if (player != entt::null) Inventory::open(player);
        }

        void updateMenu(const Entity entity, Inventory::InventoryMenu& menu) {
            const float dt = GetFrameTime();

            if (!Universe::isValid(menu.owner)) Inventory::close();

            menu.openness = GameUtil::moveTowards(menu.openness, menu.closing ? 0.0f : 1.0f, dt / OPEN_SECONDS);
            if (menu.closing && menu.openness <= 0.0f) {
                Universe::queueDestroy(entity);
                return;
            }

            const Vec2 halfScreen = renderSize() * 0.5f;
            const Vec2 mouse = Universe::getVirtualScreenPosition(GetMousePosition());
            const Vec2 offset = ((mouse - halfScreen) / halfScreen).clamp(Vec2::square(-1.0f), Vec2::square(1.0f));
            menu.tilt = menu.tilt.lerp(offset * MAX_TILT, 1.0f - std::exp(-TILT_FOLLOW * dt));

            const float pop = easeOutBack(menu.openness);
            const float scale = GameUtil::lerp(0.85f, 1.0f, pop);
            const float rise = (1.0f - pop) * -30.0f;
            const float flip = (1.0f - pop) * -0.6f;

            // don't ask me on this one
            menu.transform = MatrixMultiply(MatrixMultiply(MatrixMultiply(
                MatrixScale(scale, scale, 1.0f),
                MatrixRotateX(menu.tilt.y + flip)),
                MatrixRotateY(menu.tilt.x)),
                MatrixTranslate(0.0f, rise, 0.0f));

            menu.input = menu.closing ? UI::Input{} : UI::Input{
                .mouse = pickPanel(menu.transform, mouse),
                .pressed = IsMouseButtonPressed(MOUSE_BUTTON_LEFT),
                .down = IsMouseButtonDown(MOUSE_BUTTON_LEFT),
            };
        }

        void drawMenuContents(Entity, const Inventory::InventoryMenu& menu) {
            if (!Universe::isValid(menu.owner)) return;
            const auto* inventory = ECSLayer::registry.try_get<Powerups::PowerupInventory>(menu.owner);
            if (inventory == nullptr) return;

            const RenderTexture2D target = *AssetStore::getInventoryPanelTexture()->getRenderTexture();
            const auto w = static_cast<float>(target.texture.width);
            const auto h = static_cast<float>(target.texture.height);

            const auto* exp = ECSLayer::registry.try_get<Powerups::ExperienceTracker>(menu.owner);
            if (exp == nullptr) return;

            const UI::Context ui{.input = menu.input, .font = AssetStore::getJetbrainsMonoRegular()};

            BeginTextureMode(target);
            ClearBackground(BLANK);

            UI::panel(ui, {0.0f, 0.0f, w, h});
            UI::text(ui, "powerups", Vec2(w * 0.5f, 18.0f), 20.0f, ui.style.text, UI::Align::Center);
            UI::text(ui, std::format("{} xp", exp->experience).c_str(), Vec2(10, 18.0f), 20.0f, ui.style.text, UI::Align::Left);
            DrawLineEx(Vec2(10.0f, 34.0f), Vec2(w - 10.0f, 34.0f), 1.0f, ui.style.border);

            constexpr float rowHeight = 26.0f;
            constexpr float rowGap = 4.0f;
            float y = 42.0f;

            for (std::size_t i = 0; i < inventory->powerups.size(); ++i) {
                const auto& powerup = *inventory->powerups[i];
                const Rectangle row{10.0f, y, w - 20.0f, rowHeight};
                const float mid = row.y + row.height * 0.5f;
                const Rectangle levelUpRect{row.x + row.width - 70.0f, row.y + 4.0f, 30.0f, row.height - 8.0f};

                DrawRectangleRec(row, ui.style.row);
                UI::text(ui, std::string(powerup.name()).c_str(), Vec2(row.x + 8.0f, mid), 18.0f, ui.style.text);
                UI::text(ui, std::format("lv {}", powerup.level).c_str(), Vec2(levelUpRect.x - 8.0f, mid), 18.0f, ui.style.textDim, UI::Align::Right);

                if (powerup.isMaxLevel()) {
                    UI::text(ui, "max", Vec2(levelUpRect.x + levelUpRect.width + 30, mid), 16.0f, ui.style.textDim, UI::Align::Right);
                } else {
                    UI::text(ui, std::format("{} xp", powerup.levelCost()).c_str(), Vec2(levelUpRect.x + levelUpRect.width + 35, mid), 16.0f, ui.style.textDim, UI::Align::Right);
                }

                const bool upgradeAllowed = powerup.upgradeAllowed() && exp->experience >= powerup.levelCost();

                if (UI::button(ui, levelUpRect, "+", 24, !upgradeAllowed)) {
                    Universe::defer([owner = menu.owner, i] {
                        if (!Universe::isValid(owner)) return;
                        const auto* inv = ECSLayer::registry.try_get<Powerups::PowerupInventory>(owner);
                        if (inv == nullptr || i >= inv->powerups.size()) return;

                        auto* xp = ECSLayer::registry.try_get<Powerups::ExperienceTracker>(owner);
                        if (xp == nullptr) return;

                        xp->experience = GameUtil::saturatingSub(xp->experience, inv->powerups[i]->levelCost());
                        Powerups::levelUp(owner, *inv->powerups[i]);
                    });
                }

                y += rowHeight + rowGap;
            }

            if (inventory->powerups.empty()) {
                UI::text(ui, "no powerups yet", Vec2(w * 0.5f, h * 0.5f), 12.0f, ui.style.textDim, UI::Align::Center);
            }

            EndTextureMode();
        }

        void drawMenu(Entity, const Inventory::InventoryMenu& menu) {
            const Vec2 screen = renderSize();
            const float fade = GameUtil::clamp(menu.openness, 0.0f, 1.0f);

            DrawRectangle(0, 0, screen.xInt(), screen.yInt(), Fade(BLACK, 0.5f * fade));

            const Texture2D texture = *AssetStore::getInventoryPanelTexture()->getTexture();
            const Vec2 half = panelSize() * 0.5f;

            BeginMode3D(panelCamera());
            rlPushMatrix();
            rlMultMatrixf(MatrixToFloat(menu.transform));

            rlSetTexture(texture.id);
            rlBegin(RL_QUADS);
            rlColor4f(1.0f, 1.0f, 1.0f, fade);

            rlTexCoord2f(0.0f, 1.0f); rlVertex3f(-half.x,  half.y, 0.0f);
            rlTexCoord2f(0.0f, 0.0f); rlVertex3f(-half.x, -half.y, 0.0f);
            rlTexCoord2f(1.0f, 0.0f); rlVertex3f( half.x, -half.y, 0.0f);
            rlTexCoord2f(1.0f, 1.0f); rlVertex3f( half.x,  half.y, 0.0f);
            rlEnd();
            rlSetTexture(0);

            rlPopMatrix();
            EndMode3D();
        }
    }

    void registerAll() {
        Universe::onUpdate
            .registerCallable(handleToggle)
            .registerSystemNoView<Inventory::InventoryMenu>(updateMenu);

        Universe::prepaint
            .registerSystemNoView<Inventory::InventoryMenu>(drawMenuContents);

        Universe::onRenderUi
            .registerSystemNoView<Inventory::InventoryMenu>(drawMenu);
    }
}
