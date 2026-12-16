#include "Tin/TinPCH.hpp"
#include "Tin/Core/Logger.hpp"

#include <mutex>

namespace Tin {
    #if !defined(TIN_DIST)

    namespace {
        std::mutex logMutex;

        // Gets the time in the local timezone
        std::string CurrentDateTime() {
            std::chrono::zoned_time localTime{std::chrono::current_zone(), std::chrono::system_clock::now()};
            return std::format("{:%d-%m-%Y %H:%M:%OS}", localTime);
        }
    }

    void Logger::LogImpl(std::string_view label, uint16_t infoColor, uint16_t messageColor, std::string_view message) {
        std::scoped_lock lock(logMutex);

        std::print("{} ", CurrentDateTime());
        std::print("\033[{}m{}: ", infoColor, label);
        std::println("\033[{}m{}\033[0m", messageColor, message);
    }

    #else
        void Logger::LogImpl(std::string_view label, uint16_t infoColor, uint16_t messageColor, std::string_view message) {}
    #endif // !defined(TIN_DIST)
}
