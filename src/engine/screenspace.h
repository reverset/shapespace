#ifndef SHAPESPACE_SCREENSPACE_H
#define SHAPESPACE_SCREENSPACE_H

#include "vec.h"

namespace ScreenSpace {
    [[nodiscard]] inline Vec2 percentFromTL(const Vec2 percent) {
        return Vec2(GetScreenWidth() * percent.x, GetScreenHeight() * percent.y);
    }

    [[nodiscard]] inline Vec2 percentFromTR(const Vec2 percent) {
        return Vec2(GetScreenWidth() * (1.0f - percent.x), GetScreenHeight() * percent.y);
    }

    [[nodiscard]] inline Vec2 percentFromBL(const Vec2 percent) {
        return Vec2(GetScreenWidth() * percent.x, GetScreenHeight() * (1.0f - percent.y));
    }
}

namespace VirtualScreenSpace {
    [[nodiscard]] inline Vec2 percentFromTL(const Vec2 position) {
        return Vec2(Universe::getRenderResolutionWidth() * position.x, Universe::getRenderResolutionHeight() * position.y);
    }

    [[nodiscard]] inline Vec2 percentFromTR(const Vec2 position) {
        return Vec2(Universe::getRenderResolutionWidth() * (1.0 - position.x), Universe::getRenderResolutionHeight() * position.y);
    }

    [[nodiscard]] inline Vec2 percentFromBL(const Vec2 percent) {
        return Vec2(Universe::getRenderResolutionWidth() * percent.x, Universe::getRenderResolutionHeight() * (1.0f - percent.y));
    }
}

#endif //SHAPESPACE_SCREENSPACE_H
