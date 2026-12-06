#pragma once

#include <cstdint>
#include <limits>

namespace Tin::ECS {
    using Entity = uint32_t;
    constexpr Entity NullEntity = std::numeric_limits<Entity>::max();
}
