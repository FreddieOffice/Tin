#pragma once

#include "Tin/Core/Platform.hpp"
#include "Tin/Core/Logger.hpp"

// Debug break
#if !defined(TIN_DIST)
    #if defined(TIN_CLANG) && __has_builtin(__builtin_debugtrap)
        #define TIN_INTERNAL_DEBUGBREAK() __builtin_debugtrap()
    #elif defined(TIN_MSVC)
        #include <intrin.h>
        #define TIN_INTERNAL_DEBUGBREAK() __debugbreak()
    #elif defined(TIN_GCC)
        #if defined(TIN_PLATFORM_UNIX)
            #include <csignal>
            #define TIN_INTERNAL_DEBUGBREAK() std::raise(SIGTRAP)
        #else
            #define TIN_INTERNAL_DEBUGBREAK() __builtin_trap()
        #endif
    #else
        #include <csignal>
        #define TIN_INTERNAL_DEBUGBREAK() std::raise(SIGTRAP)
    #endif
#else
    #define TIN_INTERNAL_DEBUGBREAK()
#endif

// Assertions
#if !defined(TIN_DIST)
	#define TIN_ASSERT(check, ...) { \
        if (!(check)) { \
            Tin::Logger::Error("Assertion '{}' failed" __VA_OPT__(": {}"), #check __VA_OPT__(,) __VA_ARGS__); \
            TIN_INTERNAL_DEBUGBREAK(); \
        } \
    }
#else
    #define TIN_ASSERT(check, ...)
#endif
