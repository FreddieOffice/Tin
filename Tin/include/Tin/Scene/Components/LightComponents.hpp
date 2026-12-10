#pragma once

// Light components (directional, point and spot)
// Each one has isActive, color and intensity variables
// Position and direction are provided by the transform component

#include "glm/glm.hpp"

namespace Tin {
    struct DirectionalLight {
        glm::vec3 color = glm::vec3(1.0f, 1.0f, 1.0f);
        float intensity = 1.0f;
        bool isActive = true;
    };

    /*
    struct PointLight {
        glm::vec3 color = glm::vec3(1.0f, 1.0f, 1.0f);
        float range = 10.0f;
        float intensity = 1.0f;
        bool isActive = true;
    };

    struct SpotLight {
        glm::vec3 color = glm::vec3(1.0f, 1.0f, 1.0f);
        float range = 10.0f;
        float spotAngle = 30.0f;
        float intensity = 1.0f;
        bool isActive = true;
    };
    */
}
