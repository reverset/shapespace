#ifndef SHAPESPACE_SHAKE_H
#define SHAPESPACE_SHAKE_H
#include <algorithm>
#include <complex>

#include "engine/vec.h"

namespace Universe {
    struct Shake {
        float trauma = 0.0f;
        float decayPerSecond = 0.2;

        void add(const float amount) { trauma = std::min(trauma + amount, 1.0f); }
        void update(const float dt)  { trauma = std::max(trauma - decayPerSecond * dt, 0.0f); }

        [[nodiscard]] Vec2 offset(const float maxPixels) const {
            const double t = GetTime();
            const auto x = static_cast<float>(std::sin(t * 71.0) + std::sin(t * 113.0 + 1.3)) * 0.5f;
            const auto y = static_cast<float>(std::sin(t * 83.0 + 2.1) + std::sin(t * 127.0)) * 0.5f;
            return Vec2(x, y) * (trauma * trauma * maxPixels);
        }
    };
}

#endif //SHAPESPACE_SHAKE_H
