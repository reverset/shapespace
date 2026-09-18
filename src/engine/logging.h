#ifndef GAME_LOGGING_H
#define GAME_LOGGING_H

#include <iostream>
#include <chrono>
#include <format>

#include "util.h"

#define NEW_LOGGER(name) Logging::Logger(#name)

namespace Logging {
    inline bool loggingEnabled = true;

    template <typename... Args>
    void log(std::format_string<Args...> fs, Args&&... args) {
        if (!loggingEnabled) return;
        const auto now = std::chrono::system_clock::now();

        std::cout << '[' << now << "] [INFO] " << std::format(fs, std::forward<Args>(args)...) << std::endl;
    }

    template <typename... Args>
    void logWarn(std::format_string<Args...> fs, Args&&... args) {
        if (!loggingEnabled) return;
        const auto now = std::chrono::system_clock::now();

        std::cerr << '[' << now << "] [WARN] " << std::format(fs, std::forward<Args>(args)...) << std::endl;
    }

    template <typename... Args>
    void logError(std::format_string<Args...> fs, Args&&... args) {
        if (!loggingEnabled) return;
        const auto now = std::chrono::system_clock::now();

        std::cerr << '[' << now << "] [ERR!] " << std::format(fs, std::forward<Args>(args)...) << std::endl;
    }

    class Logger {
        std::string name;

    public:
        explicit Logger(const std::string& name) {
            this->name = name;
        }

        template <typename... Args>
        void log(std::format_string<Args...> fs, Args&&... args) {
            const auto msg = std::format(fs, std::forward<Args>(args)...);
            Logging::log("[{}] {}", name, msg);
        }

        template <typename... Args>
        void logWarn(std::format_string<Args...> fs, Args&&... args) {
            const auto msg = std::format(fs, std::forward<Args>(args)...);
            Logging::logWarn("[{}] {}", name, msg);
        }

        template <typename... Args>
        void logError(std::format_string<Args...> fs, Args&&... args) {
            const auto msg = std::format(fs, std::forward<Args>(args)...);
            Logging::logError("[{}] {}", name, msg);
        }
    };
}

#endif //GAME_LOGGING_H