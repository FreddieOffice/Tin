#pragma once

// Common engine stuff
#include "Tin/Core/Logger.hpp"

// Platform
#include "Tin/Core/Platform.hpp"

#ifdef TIN_PLATFORM_WINDOWS
    #include <windows.h>
#endif

// General
#include <utility>
#include <limits>
#include <typeindex>
#include <type_traits>

// Data types, containers
#include <cstdint>
#include <unordered_map>
#include <array>
#include <vector>
#include <string>
#include <tuple>

// Streams and I/O
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>

// Functional and logic
#include <algorithm>

// Memory
#include <mutex>
#include <memory>

// Time, system, concurrency
#include <chrono>
#include <ctime>

// Vendor
#include "glad/gl.h"
#include "GLFW/glfw3.h"

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"
#include "glm/gtx/rotate_vector.hpp"
#include "glm/gtx/vector_angle.hpp"

#include "entt/entt.hpp"

#include "stb/stb_image.h"
#include "stb/stb_image_write.h"
//#include "stb/stb_image_resize2.h"

#include "miniaudio/miniaudio.h"
