#pragma once

// Common engine stuff
#include "Tin/Core/Logger.hpp"
//#include "Tin/Core/Assertions.hpp"

// Standard library
#include <cstdint>
#include <array>
#include <vector>
#include <string>
#include <string_view>
#include <tuple>

#include <utility>
#include <algorithm>
#include <memory>
#include <chrono>

#include <fstream>
#if !defined(TIN_DIST)
    #include <format>
    #include <print>
#endif

// Vendor
#include "glad/gl.h"
#include "GLFW/glfw3.h"

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"
#include "glm/gtx/rotate_vector.hpp"
#include "glm/gtx/vector_angle.hpp"
