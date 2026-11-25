#ifndef GAME_ANIM_H
#define GAME_ANIM_H

#include <functional>

#include "universe.h"

template <typename T>
struct Tween {
    using Tweener = std::function<T(double)>;

    Tweener tweener;
    bool usesGameTime = true;

    Timestamp startTime = Timestamp::longAgo();
    Duration desiredLength;


    explicit Tween(const Duration length, const Tweener& tweener, const bool usesGameTime = true)
        : tweener(tweener), usesGameTime(usesGameTime), desiredLength(length) {}

    void start() {
        startTime = Timestamp::now();
    }

    [[nodiscard]] bool hasStarted() const {
        return startTime != Timestamp::longAgo();
    }

    [[nodiscard]] bool isFinished() const {
        return hasStarted() && hasElapsed(desiredLength);
    }

    [[nodiscard]] std::optional<T> calculate() const {
        if (!hasStarted()) return std::nullopt;

        const double norm = startTime.normalizedElapsed(desiredLength);

        return tweener(norm);
    }

    void stop() {
        startTime = Timestamp::longAgo();
    }

private:
    [[nodiscard]] bool hasElapsed(const Duration dur) const {
        if (usesGameTime) return startTime.hasElapsed(dur);
        return startTime.hasElapsedRealTime(dur);
    }
};

namespace Tweeners {
    [[nodiscard]] constexpr std::function<double(double)> lerp(const double start, const double end) {
        return [=](const double dt) {
            return GameUtil::lerp(start, end, dt);
        };
    }

    [[nodiscard]] constexpr std::function<std::string(double)> typewriter(const std::string text) {
        return [=](const double dt) {
            return text.substr(0, static_cast<unsigned long>(dt * text.size()));
        };
    }
}

namespace Anim {
}

#endif
