#ifndef SHAPESPACE_GEOMETRY_H
#define SHAPESPACE_GEOMETRY_H

#include "vec.h"

namespace Geometry {
    struct LocalBox {
        Vec2 offset;
        Vec2 dimensions;

        [[nodiscard]] bool overlaps(const LocalBox& other) const {
            const bool overlapX = (offset.x < other.offset.x + other.dimensions.x) &&
                            (offset.x + dimensions.x > other.offset.x);

            const bool overlapY = (offset.y < other.offset.y + other.dimensions.y) &&
                            (offset.y + dimensions.y > other.offset.y);

            return overlapX && overlapY;
        }
    };
}

#endif //SHAPESPACE_GEOMETRY_H
