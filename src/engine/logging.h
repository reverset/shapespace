#ifndef GAME_LOGGING_H
#define GAME_LOGGING_H

#include <iostream>
#include <chrono>
#include <cstdlib>
#include <format>
#include <source_location>
#include <string_view>

#if __has_include(<stacktrace>)
#include <stacktrace>
#endif

#include "util.h"

#define NEW_LOGGER(name) Logging::Logger(#name)

namespace Logging {
    inline bool loggingEnabled = true;

    inline void logStacktrace(const std::source_location where = std::source_location::current()) {
#if __has_include(<stacktrace>)
        std::cerr << where.file_name() << ':' << where.line()
                  << " in " << where.function_name() << '\n'
                  << std::stacktrace::current()
                  << std::flush;
#else
        std::cerr << "stack trace not available for this platform." << std::endl;;
#endif
    }

    [[noreturn]] inline void fatal(const std::string_view message, const std::source_location where = std::source_location::current()) {
        std::cerr << "Fatal: " << message << '\n';
        logStacktrace(where);

        std::abort();
    }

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
