#ifndef SHAPESPACE_SCREENSPACE_H
#define SHAPESPACE_SCREENSPACE_H

#include "vec.h"

namespace ScreenSpace {
    [[nodiscard]] inline Vec2 percentFromTL(const Vec2 percent) {
        return Vec2(GetScreenWidth() * percent.x, GetScreenHeight() * percent.y);
    }

    [[nodiscard]] inline Vec2 percentFromBL(const Vec2 percent) {
        return Vec2(GetScreenWidth() * percent.x, GetScreenHeight() * (1.0f - percent.y));
    }
}

#endif //SHAPESPACE_SCREENSPACE_H
