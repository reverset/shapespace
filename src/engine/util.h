#ifndef GAME_UTIL_H
#define GAME_UTIL_H

#include <vector>
#include <functional>
#include <utility>
#include <memory>
#include <string>
#include <stdexcept>
#include <cmath>
#include <concepts>
#include <numbers>
#include <type_traits>

#include "raylib.h"

namespace GameUtil {
    constexpr float PI_FOURTH = PI / 4.0f;
    constexpr float PI_SIXTH = PI / 6.0f;
    constexpr float TAU = 2.0f * PI;

    template <typename T>
    void insertSorted(std::vector<T>* list, T&& item, const std::function<int(const T&, const T&)>& comparator) {
        for (size_t i = 0; i < list->size(); i++) {
            if (comparator(list->at(i), item) >= 0) {
                list->insert(list->begin() + i, std::forward<T>(item));
                return;
            }
        }
        list->push_back(std::forward<T>(item));
    }


    template <typename T>
    [[nodiscard]] constexpr T clamp(const T val, const T min, const T max) {
        return std::min(std::max(val, min), max);
    }

    template <typename T>
    [[nodiscard]] constexpr T moveTowards(const T val, const T target, const T delta) {
        T actualDelta = std::min(delta, std::abs(target - val));
        return val + std::copysign(actualDelta, target - val);
    }

    template <typename T>
    [[nodiscard]] constexpr T lerp(const T val, const T target, const T delta) {
        return val + (target - val) * delta;
    }

    namespace detail {
        template <std::floating_point T>
        [[nodiscard]] constexpr T wrap(T value, T min, T max) {
            if (value >= min && value < max) return value;

            const T period = max - min;
            const T result = value < min
                ? max + std::fmod(value - min, period)
                : min + std::fmod(value - max, period);
            return result == max ? min : result;
        }

        template <std::floating_point T>
        [[nodiscard]] constexpr T wrappedDelta(T val, T target, T min, T max) {
            const T distance = target - val;
            const T half = (max - min) / 2;
            if (distance > half) return (target - max) + (min - val);
            if (distance < -half) return (max - val) + (target - min);
            return distance;
        }
    }

    template <std::floating_point T>
    [[nodiscard]] constexpr T moveTowardsWrapped(T val, T target, T delta, T min, T max) {
        val = detail::wrap(val, min, max);
        target = detail::wrap(target, min, max);
        const T distance = detail::wrappedDelta(val, target, min, max);
        if (delta >= std::abs(distance)) return target;
        return detail::wrap(val + std::copysign(delta, distance), min, max);
    }

    template <std::floating_point T>
    [[nodiscard]] constexpr T lerpWrapped(T val, T target, T factor, T min, T max) {
        val = detail::wrap(val, min, max);
        target = detail::wrap(target, min, max);
        if (factor == 1) return target;
        return detail::wrap(val + detail::wrappedDelta(val, target, min, max) * factor, min, max);
    }

    template <std::floating_point T>
    [[nodiscard]] constexpr T moveTowardsAngle(T val, T target, T delta) {
        return moveTowardsWrapped(val, target, delta, -std::numbers::pi_v<T>, std::numbers::pi_v<T>);
    }

    template <std::floating_point T>
    [[nodiscard]] constexpr T lerpAngle(T val, T target, T factor) {
        return lerpWrapped(val, target, factor, -std::numbers::pi_v<T>, std::numbers::pi_v<T>);
    }

    template <typename T>
    [[nodiscard]] constexpr bool isApprox(const T lhs, const T rhs, float epsilon = 0.000001f) {
        return std::abs(lhs - rhs) < epsilon;
    }

    template <std::floating_point T>
    [[nodiscard]] constexpr T scaledExponential(const T x, const T k) {
        if (k == 0.0f) return 0.0f;
        return (std::pow(std::numbers::e, k*x) - 1) /  (std::pow(std::numbers::e, k) - 1);
    }

    [[nodiscard]] inline Rectangle centeredRect(const float x, const float y, const float w, const float h) {
        return {
            x - w*0.5f,
            y - h*0.5f,
            w,
            h,
        };
    }

    // copied from raylib, just made it constexpr
    [[nodiscard]] constexpr Color fade1(const Color color, float alpha)
    {
        Color result = color;

        if (alpha < 0.0f) alpha = 0.0f;
        else if (alpha > 1.0f) alpha = 1.0f;

        result.a = static_cast<unsigned char>(255.0f * alpha);

        return result;
    }

    [[nodiscard]] constexpr Color colorLerp(const Color a, const Color b, float delta) {
        return {
            static_cast<unsigned char>(lerp(static_cast<float>(a.r), static_cast<float>(b.r), delta)),
            static_cast<unsigned char>(lerp(static_cast<float>(a.g), static_cast<float>(b.g), delta)),
            static_cast<unsigned char>(lerp(static_cast<float>(a.b), static_cast<float>(b.b), delta)),
            static_cast<unsigned char>(lerp(static_cast<float>(a.a), static_cast<float>(b.a), delta)),
        };
    }

    [[nodiscard]] constexpr std::string repeatStr(const std::string_view desired, const std::size_t amount) {
        std::string result;
        result.reserve(desired.size() * amount);

        for (std::size_t i = 0; i < amount; i++) {
            result.append(desired);
        }
        return result;
    }

    template <typename T>
    [[nodiscard]] T saturatingSub(const T lhs, const T rhs) requires std::is_unsigned_v<T> {
        if (rhs > lhs) return 0;
        return lhs - rhs;
    }

    template <std::integral T = int, std::floating_point U = float>
    [[nodiscard]] U angleSpread(T count, U spread, T i) {
        return count > 1
            ? (static_cast<U>(i) - static_cast<U>(count - 1) / 2.0) * (spread / static_cast<U>(count - 1))
            : 0.0;
    }
}

#endif //GAME_UTIL_H
