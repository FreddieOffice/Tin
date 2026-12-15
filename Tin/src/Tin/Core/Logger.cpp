#include "Tin/TinPCH.hpp"
#include "Tin/Core/Logger.hpp"

namespace Tin {
    namespace Logger {
        #if !defined(TIN_DIST)

        namespace {
            std::mutex logMutex;

            std::string CurrentDateTime() {
                // Get time in the local timezone
                std::chrono::zoned_time localTime{std::chrono::current_zone(), std::chrono::system_clock::now()};
                return std::format("{:%d-%m-%Y %H:%M:%OS}", localTime);
            }

            // Dark green - 32
            // Dark yellow - 33
            // Dark red - 31
            // Bright green - 92
            // Bright yellow - 93
            // Bright red - 91
            void Log(std::string_view label, uint16_t infoColor, uint16_t messageColor, std::string_view message) {
                std::scoped_lock lock(logMutex);

                std::print("{} ", CurrentDateTime());
                std::print("\033[{}m{}: ", infoColor, label);
                std::println("\033[{}m{}\033[0m", messageColor, message);
            }
        }

        void Info(std::string_view message) {
            Log("Info", 92, 32, message);
        }

        void Warn(std::string_view message) {
            Log("Warning", 93, 33, message);
        }

        void Error(std::string_view message) {
            Log("Error", 91, 31, message);
        }

        #elif defined(TIN_DIST)

        void Info(std::string_view message) {}
        void Warn(std::string_view message) {}
        void Error(std::string_view message) {}

        #endif
    }
}
