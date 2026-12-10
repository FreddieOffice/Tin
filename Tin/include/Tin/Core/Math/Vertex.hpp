#pragma once

#include "glm/glm.hpp"

namespace Tin {
    struct Vertex {
        glm::vec3 Position;
        glm::vec3 Normal;
        glm::vec2 TextureUV;

        Vertex(glm::vec3 position, glm::vec3 normal, glm::vec2 textureUV) : Position(position), Normal(normal), TextureUV(textureUV) {}
    };
}
