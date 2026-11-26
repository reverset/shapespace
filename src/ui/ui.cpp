#include "ui.h"

#include <cmath>

namespace UI {
    bool hovered(const Context& ctx, const Rectangle rect) {
        return ctx.input.mouse.has_value() && CheckCollisionPointRec(*ctx.input.mouse, rect);
    }

    void panel(const Context& ctx, const Rectangle rect) {
        DrawRectangleRec(rect, ctx.style.panel);
        DrawRectangleLinesEx(rect, 1.0f, ctx.style.border);
    }

    void text(const Context& ctx, const char* str, const Vec2 pos, const float size, const Color color, const Align align) {
        constexpr float spacing = 1.0f;
        const Vec2 extent = ctx.font->measure(str, size, spacing);

        float x = pos.x;
        if (align == Align::Center) x -= extent.x * 0.5f;
        else if (align == Align::Right) x -= extent.x;

        ctx.font->render(str, Vec2(std::round(x), std::round(pos.y - extent.y * 0.5f)), size, spacing, color);
    }

    bool button(const Context& ctx, const Rectangle rect, const char* label, const float textSize, const bool disabled) {
        const bool hover = hovered(ctx, rect);
        Color fill = !hover ? ctx.style.button
                         : ctx.input.down ? ctx.style.buttonDown
                         : ctx.style.buttonHover;
        if (disabled) fill = ctx.style.buttonDown; // replace

        DrawRectangleRec(rect, fill);
        DrawRectangleLinesEx(rect, 1.0f, ctx.style.border);
        text(ctx, label, Vec2(rect.x + rect.width * 0.5f, rect.y + rect.height * 0.5f), textSize, ctx.style.text, Align::Center);

        return hover && ctx.input.pressed && !disabled;
    }
}
