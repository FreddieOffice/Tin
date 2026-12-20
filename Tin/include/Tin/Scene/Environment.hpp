#pragma once

#include "Tin/Core/Math/Color.hpp"

#include "glm/glm.hpp"

#include <string>
#include <array>

namespace Tin {
    enum class SkyType {
        Skybox,
        SolidColor
    };

    struct Fog {
        bool useFog = false;
        glm::vec3 color = glm::vec3(0.5f);
        float start = 0.0f;
        float end = 300.0f;
    };

    struct Environment {
        // Sky
        SkyType type;
        std::array<std::string, 6> skyboxFaces;
        Color solidColor;

        // Lighting
        glm::vec3 ambient = glm::vec3(0.2f);

        // Fog
        Fog fog;
    };
}
