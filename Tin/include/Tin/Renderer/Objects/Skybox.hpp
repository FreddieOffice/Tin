#pragma once

#include <string>
#include <array>

namespace Tin {
    class Skybox {
    public:
        // Faces must be in this order:
        // +X (right),
        // -X (left),
        // +Y (top),
        // -Y (bottom),
        // +Z (front),
        // -Z (back)
        explicit Skybox(const std::array<std::string, 6>& faces);

        // Destroys the skybox
        void Destroy();

        // Returns the skyboxes faces
        [[nodiscard]] const std::array<std::string, 6> GetFaces() const;
        // Returns the skybox's cubemap texture id
        [[nodiscard]] uint32_t GetCubemapId() const;
    private:
        uint32_t m_cubemapId;
        std::array<std::string, 6> m_faces{};
    };
}
