#ifndef SHAPESPACE_GEOMETRY_H
#define SHAPESPACE_GEOMETRY_H

#include "vec.h"

namespace Geometry {
    struct LocalBox {
        Vec2 dimensions;
        Vec2 offset;

        explicit LocalBox(const Vec2& dim, const Vec2 offset = Vec2::zero()) : dimensions(dim), offset(offset) {}

        [[nodiscard]] static LocalBox offByHalf(const Vec2& dim) {
            return LocalBox(dim, Vec2(-dim.x, -dim.y) * 0.5f);
        }

        [[nodiscard]] bool overlaps(const Vec2 position, const LocalBox& other, const Vec2 otherPosition) const {
            const Vec2 worldPosition = position + offset;
            const Vec2 otherWorldPosition = otherPosition + other.offset;

            const bool overlapX = (worldPosition.x < otherWorldPosition.x + other.dimensions.x) &&
                            (worldPosition.x + dimensions.x > otherWorldPosition.x);

            const bool overlapY = (worldPosition.y < otherWorldPosition.y + other.dimensions.y) &&
                            (worldPosition.y + dimensions.y > otherWorldPosition.y);

            return overlapX && overlapY;
        }
    };
}

#endif //SHAPESPACE_GEOMETRY_H
