#ifndef SHAPESPACE_GEOMETRY_H
#define SHAPESPACE_GEOMETRY_H

#include "vec.h"

namespace Geometry {
    struct LocalBox {
        Vec2 offset;
        Vec2 dimensions;
    };
}

#endif //SHAPESPACE_GEOMETRY_H
