#pragma once

#include "Tin/Renderer/Objects/Mesh.hpp"
#include "Tin/Renderer/Resources/Material.hpp"

#include <memory>

namespace Tin {
    // MeshRenderer component
    struct MeshRenderer {
        std::shared_ptr<Mesh> meshAsset = nullptr;
        std::shared_ptr<Material> material = nullptr;

        bool isVisible = true;
    };
}
