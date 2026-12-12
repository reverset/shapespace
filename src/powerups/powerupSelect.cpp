#include "powerupSelect.h"

#include <algorithm>
#include <string>
#include <vector>

#include "assetstore.h"
#include "engine/anim.h"
#include "engine/randomGen.h"
#include "engine/screenspace.h"
#include "engine/universe.h"
#include "inventory/inventory.h"
#include "powerups/powerups.h"
#include "scenes/pauseMenu.h"

namespace {
    constexpr float OPEN_SECONDS = 0.2f;
    constexpr std::size_t MAX_SLOTS = 2;

    constexpr std::size_t SLOT_TICKS[MAX_SLOTS] = {18, 24};
    constexpr float SLOT_DURATION[MAX_SLOTS] = {1.4f, 1.9f};

    constexpr float FLASH_DECAY = 8.0f;
    constexpr float SETTLE_POP_SECONDS = 0.35f;

    constexpr float PANEL_WIDTH = 400.0f;
    constexpr float PANEL_HEADER = 46.0f;
    constexpr float PANEL_PADDING = 15.0f;
    constexpr float BUTTON_WIDTH = PANEL_WIDTH - PANEL_PADDING * 2.0f;
    constexpr float BUTTON_HEIGHT = 70.0f;
    constexpr float BUTTON_GAP = 10.0f;
    constexpr float BUTTON_INSET = 10.0f;

    constexpr float LABEL_SIZE = 18.0f;
    constexpr float DESCRIPTION_SIZE = 18.0f;
    constexpr float DESCRIPTION_LINE_HEIGHT = 13.0f;
    constexpr std::size_t DESCRIPTION_MAX_LINES = 3;

    Entity findMenu() {
        return ECS::registry.view<PowerupSelect::PowerupSelectMenu>().front();
    }

    void pause(PowerupSelect::PowerupSelectMenu& menu) {
        menu.resumeTimeScale = Universe::getTimeScale();
        Universe::setTimeScale(0.0);
    }

    void roll(PowerupSelect::PowerupSelectMenu& menu, const Entity owner, std::vector<std::size_t> available) {
        menu.owner = owner;
        menu.choices = std::move(available);
        menu.names.clear();
        menu.descriptions.clear();
        for (const auto idx : menu.choices) {
            const auto powerup = Powerups::catalog()[idx]();
            menu.names.emplace_back(powerup->name());
            menu.descriptions.emplace_back(powerup->description());
        }

        const std::size_t n = menu.choices.size();

        std::vector<std::size_t> order(n);
        for (std::size_t i = 0; i < n; ++i) order[i] = i;
        const std::size_t slotCount = std::min(n, MAX_SLOTS);
        for (std::size_t i = 0; i < slotCount; ++i) {
            std::swap(order[i], order[RandomGen::randomSizet(i, n - 1)]);
        }

        menu.slots.clear();
        for (std::size_t i = 0; i < slotCount; ++i) {
            const std::size_t ticks = SLOT_TICKS[i];
            const std::size_t landing = order[i];

            menu.slots.push_back(PowerupSelect::Slot{
                .start = (landing + n - ticks % n) % n,
                .ticks = ticks,
                .duration = SLOT_DURATION[i],
            });
        }
    }
}

namespace PowerupSelect {
    std::size_t Slot::step() const {
        if (settled()) return ticks;
        const float u = GameUtil::clamp(elapsed / duration, 0.0f, 1.0f);
        const float eased = 1.0f - (1.0f - u) * (1.0f - u);
        return std::min(static_cast<std::size_t>(eased * static_cast<float>(ticks)), ticks);
    }

    bool isOpen() {
        const Entity e = findMenu();
        return e != entt::null && !ECS::registry.get<PowerupSelectMenu>(e).closing;
    }

    void open(const Entity owner) {
        if (PauseMenu::isOpen()) return;
        if (isOpen()) return;

        auto available = Powerups::available(owner);
        if (available.empty()) {
            close();
            return;
        }

        if (const Entity existing = findMenu(); existing != entt::null) {
            auto& menu = ECS::registry.get<PowerupSelectMenu>(existing);
            menu.closing = false;
            roll(menu, owner, std::move(available));
            pause(menu);
            return;
        }

        if (Universe::isBusy()) {
            Universe::defer([owner] { open(owner); });
            return;
        }

        Inventory::close();

        PowerupSelectMenu menu;
        roll(menu, owner, std::move(available));
        pause(menu);
        Universe::makeEntity(std::move(menu));
    }

    void close() {
        const Entity e = findMenu();
        if (e == entt::null) return;

        auto& menu = ECS::registry.get<PowerupSelectMenu>(e);
        if (menu.closing) return;

        menu.closing = true;
        Universe::setTimeScale(menu.resumeTimeScale);
    }
}

namespace PowerupSelectSystems {
    namespace {
        void updateMenu(const Entity entity, PowerupSelect::PowerupSelectMenu& menu) {
            const float dt = GetFrameTime();

            if (!menu.closing && !Universe::isValid(menu.owner)) PowerupSelect::close();

            menu.openness = GameUtil::moveTowards(menu.openness, menu.closing ? 0.0f : 1.0f, dt / OPEN_SECONDS);
            if (menu.closing && menu.openness <= 0.0f) {
                Universe::queueDestroy(entity);
                return;
            }

            const bool frozen = PauseMenu::isOpen();

            if (!frozen && !menu.closing) {
                for (auto& slot : menu.slots) {
                    if (slot.settled()) {
                        slot.settlePop = GameUtil::moveTowards(slot.settlePop, 1.0f, dt / SETTLE_POP_SECONDS);
                    } else {
                        slot.elapsed += dt;
                    }

                    if (const std::size_t step = slot.step(); step != slot.lastStep) {
                        slot.lastStep = step;
                        slot.flash = 1.0f;
                    }

                    slot.flash = std::max(0.0f, slot.flash - dt * FLASH_DECAY);
                }
            }

            menu.input = menu.closing || frozen ? UI::Input{} : UI::Input{
                .mouse = VirtualScreenSpace::getMouse(),
                .pressed = IsMouseButtonPressed(MOUSE_BUTTON_LEFT),
                .down = IsMouseButtonDown(MOUSE_BUTTON_LEFT),
            };
        }

        float fitTextSize(const UI::Context& ui, const char* str, const float maxWidth, float size) {
            while (size > 8.0f && ui.font->measure(str, size, 1.0f).x > maxWidth) size -= 1.0f;
            return size;
        }

        std::vector<std::string> wrapText(const UI::Context& ui, const std::string& str, const float size, const float maxWidth, const std::size_t maxLines) {
            const auto fits = [&](const std::string& line) { return ui.font->measure(line.c_str(), size, 1.0f).x <= maxWidth; };

            std::vector<std::string> lines;
            std::string line;
            bool truncated = false;

            const auto push = [&] {
                if (lines.size() >= maxLines) {
                    truncated = true;
                    return;
                }
                lines.push_back(line);
                line.clear();
            };

            std::size_t pos = 0;
            while (pos <= str.size() && !truncated) {
                const std::size_t end = std::min(str.find_first_of(" \n", pos), str.size());
                const std::string word = str.substr(pos, end - pos);

                if (!word.empty()) {
                    std::string candidate = line.empty() ? word : line + " " + word;
                    if (!line.empty() && !fits(candidate)) {
                        push();
                        candidate = word;
                    }
                    line = std::move(candidate);
                }

                if (end < str.size() && str[end] == '\n') push();
                pos = end + 1;
            }
            if (!line.empty() && !truncated) push();

            if (truncated && !lines.empty()) {
                auto& last = lines.back();
                while (!last.empty() && !fits(last + "...")) last.pop_back();
                last += "...";
            }

            return lines;
        }

        Rectangle expand(const Rectangle r, const float by) {
            return {r.x - by, r.y - by, r.width + by * 2.0f, r.height + by * 2.0f};
        }

        void drawButtonContents(const UI::Context& ui, const Rectangle rect, const std::string& name, const std::string& description, const bool settled) {
            const float innerWidth = rect.width - BUTTON_INSET * 2.0f;
            const float x = rect.x + BUTTON_INSET;

            const float nameY = rect.y + 14.0f;
            const float nameSize = fitTextSize(ui, name.c_str(), innerWidth, LABEL_SIZE);
            UI::text(ui, name.c_str(), Vec2(x, nameY), nameSize, settled ? ui.style.text : ui.style.textDim);

            const Color descColor = settled ? ui.style.textDim : Fade(ui.style.textDim, 0.6f);
            float y = rect.y + 32.0f;
            for (const auto& line : wrapText(ui, description, DESCRIPTION_SIZE, innerWidth, DESCRIPTION_MAX_LINES)) {
                UI::text(ui, line.c_str(), Vec2(x, y), DESCRIPTION_SIZE, descColor);
                y += DESCRIPTION_LINE_HEIGHT;
            }
        }

        void drawMenu(Entity, const PowerupSelect::PowerupSelectMenu& menu) {
            if (menu.choices.empty()) return;

            const float t = GameUtil::clamp(menu.openness, 0.0f, 1.0f);
            const float width = VirtualScreenSpace::getWidth();
            const float height = VirtualScreenSpace::getHeight();

            DrawRectangle(0, 0, static_cast<int>(width), static_cast<int>(height), Fade(BLACK, 0.5f * t));

            const UI::Context ui{.input = menu.input, .font = AssetStore::getJetbrainsMonoRegular()};

            const auto count = static_cast<float>(menu.slots.size());
            const float panelHeight = PANEL_HEADER + count * BUTTON_HEIGHT + (count - 1.0f) * BUTTON_GAP + PANEL_PADDING;

            const float rise = (1.0f - Anim::easeOutBack(t)) * (height * 0.5f + panelHeight);
            const Vec2 center = VirtualScreenSpace::center() + Vec2(0.0f, rise);

            const Rectangle panel = UI::centeredRect({center.x, center.y, PANEL_WIDTH, panelHeight});
            UI::panel(ui, panel);

            const bool allSettled = std::ranges::all_of(menu.slots, &PowerupSelect::Slot::settled);
            UI::text(ui, allSettled ? "pick a powerup" : "rolling...", Vec2(center.x, panel.y + 20.0f), 22.0f, ui.style.text, UI::Align::Center);
            DrawLineEx(Vec2(panel.x + 10.0f, panel.y + 38.0f), Vec2(panel.x + panel.width - 10.0f, panel.y + 38.0f), 1.0f, ui.style.border);

            for (std::size_t i = 0; i < menu.slots.size(); ++i) {
                const auto& slot = menu.slots[i];
                const std::size_t shown = slot.shown(menu.choices.size());

                const Rectangle rect{
                    panel.x + PANEL_PADDING,
                    panel.y + PANEL_HEADER + static_cast<float>(i) * (BUTTON_HEIGHT + BUTTON_GAP),
                    BUTTON_WIDTH, BUTTON_HEIGHT
                };

                if (!slot.settled()) {
                    DrawRectangleRec(rect, ui.style.row);
                    DrawRectangleRec(rect, Fade(ui.style.buttonHover, slot.flash * 0.45f));
                    DrawRectangleLinesEx(rect, 1.0f, ui.style.textDim);
                    drawButtonContents(ui, rect, menu.names[shown], menu.descriptions[shown], false);
                    continue;
                }

                if (slot.settlePop < 1.0f) {
                    const float pop = Anim::easeOutCubic(slot.settlePop);
                    DrawRectangleLinesEx(expand(rect, (1.0f - pop) * 10.0f), 2.0f, Fade(ui.style.border, 1.0f - pop));
                }

                const bool clicked = UI::button(ui, rect, "");
                drawButtonContents(ui, rect, menu.names[shown], menu.descriptions[shown], true);

                if (clicked) {
                    const std::size_t catalogIdx = menu.choices[shown];
                    Universe::defer([owner = menu.owner, catalogIdx] {
                        Powerups::grant(owner, Powerups::catalog()[catalogIdx]());
                    });
                    PowerupSelect::close();
                }
            }
        }
    }

    void registerAll() {
        Universe::onUpdate
            .registerSystemNoView<PowerupSelect::PowerupSelectMenu>(updateMenu);

        Universe::onRenderUi
            .registerSystemNoView<PowerupSelect::PowerupSelectMenu>(drawMenu);
    }
}
