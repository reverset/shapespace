#ifndef SHAPESPACE_UI_H
#define SHAPESPACE_UI_H

#include <optional>

#include <raylib.h>

#include "engine/resource.h"
#include "engine/vec.h"

// immediate-style UI for simplicity
namespace UI {
    enum class Align { Left, Center, Right };

    struct Style {
        Color panel = {16, 18, 28, 200};
        Color border = {255, 172, 230, 255};
        Color row = {26, 30, 46, 255};
        Color button = {80, 40, 50, 255};
        Color buttonHover = {200, 88, 140, 255};
        Color buttonDown = {32, 38, 60, 255};
        Color text = RAYWHITE;
        Color textDim = {140, 148, 170, 255};
    };

    struct Input {
        std::optional<Vec2> mouse;
        bool pressed = false;
        bool down = false;
    };

    struct Context {
        Input input;
        TextFont* font;
        Style style{};
    };

    [[nodiscard]] bool hovered(const Context& ctx, Rectangle rect);

    void panel(const Context& ctx, Rectangle rect);

    void text(const Context& ctx, const char* str, Vec2 pos, float size, Color color, Align align = Align::Left);

    [[nodiscard]] bool button(const Context& ctx, Rectangle rect, const char* label, float textSize = 12.0f, bool disabled = false);

    bool toggleButton(const Context& ctx, Rectangle rect, bool& value, bool disabled = false);

    [[nodiscard]] inline Rectangle centeredRect(const Rectangle&& rect) {
        return { .x = rect.x - rect.width / 2, .y = rect.y - rect.height / 2, .width = rect.width, .height = rect.height };
    }

    [[nodiscard]] bool toggleButton(const Context& ctx, Rectangle rect, const char* label, bool& value, float textSize = 12.0f, bool disabled = false);
}

#endif //SHAPESPACE_UI_H
