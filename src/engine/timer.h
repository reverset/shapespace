#ifndef GAME_TIMER_H
#define GAME_TIMER_H

struct Duration {
    std::uint64_t millis = 0;

    static constexpr Duration ofSeconds(const double seconds) {
        return Duration(static_cast<std::uint64_t>(seconds * 1000));
    }

    static constexpr Duration zero() {
        return Duration(0);
    }

    template <std::floating_point T = double>
    [[nodiscard]] constexpr T toSeconds() const {
        return static_cast<T>(millis) / static_cast<T>(1000.0);
    }

    [[nodiscard]] constexpr std::uint64_t toMillis() const {
        return millis;
    }

    constexpr explicit Duration() = default;

    constexpr explicit Duration(const std::uint64_t millis) {
        this->millis = millis;
    }

    constexpr Duration operator+(const Duration other) const {
        return Duration(millis + other.millis);
    }

    constexpr Duration operator-(const Duration other) const {
        return Duration(millis - other.millis);
    }
};

#endif //GAME_TIMER_H