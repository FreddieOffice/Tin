#pragma once

#include "Tin/Core/Math/Color.hpp"

#include "Tin/Renderer/Resources/Shader.hpp"
#include "Tin/Renderer/Resources/Texture.hpp"

namespace Tin {
    struct Material {
        Color color = Color(0.5f, 0.5f, 0.5f);
        std::shared_ptr<Texture> colorMap = nullptr;
        std::shared_ptr<Texture> specularMap = nullptr;
        float specularStrength = 0.5f;
        float shininess = 32.0f;

        // Default constructor
        // Makes a gray colored material
        Material() = default;

        explicit Material(const Color& color, std::shared_ptr<Texture> colorMap = nullptr, std::shared_ptr<Texture> specularMap = nullptr);

        void Bind(Shader& shader) const;
    };
}
