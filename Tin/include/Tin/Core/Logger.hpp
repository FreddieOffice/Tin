#pragma once

#include <format>
#include <memory>

namespace Tin {
    class Logger {
    public:
        Logger() = delete;

        // Dark green - 32
        // Dark yellow - 33
        // Dark red - 31
        // Bright green - 92
        // Bright yellow - 93
        // Bright red - 91

        #if !defined(TIN_DIST)

        template <typename... Args>
        static void Info(std::format_string<Args...> fmt, Args&&... args) {
            LogImpl("Info", 92, 32, std::format(fmt, std::forward<Args>(args)...));
        };

        template <typename... Args>
        static void Warn(std::format_string<Args...> fmt, Args&&... args) {
            LogImpl("Warning", 93, 33, std::format(fmt, std::forward<Args>(args)...));
        };

        template <typename... Args>
        static void Error(std::format_string<Args...> fmt, Args&&... args) {
            LogImpl("Error", 91, 31, std::format(fmt, std::forward<Args>(args)...));
        }

        #else

        template <typename... Args>
        static void Info(std::format_string<Args...> fmt, Args&&... args) {}

        template <typename... Args>
        static void Warn(std::format_string<Args...> fmt, Args&&... args) {}

        template <typename... Args>
        static void Error(std::format_string<Args...> fmt, Args&&... args) {}

        #endif // !defined(TIN_DIST)
    private:
        static void LogImpl(std::string_view label, uint16_t infoColor, uint16_t messageColor, std::string_view message);
    };
}
