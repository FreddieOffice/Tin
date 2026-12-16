#include "Tin/TinPCH.hpp"
#include "Tin/Renderer/Objects/Skybox.hpp"

#include "stb/stb_image.h"

namespace Tin {
    Skybox::Skybox(const std::array<std::string, 6>& faces) : m_faces(faces) {
        // Generate the cubemap texture
        glGenTextures(1, &m_cubemapId);
        glBindTexture(GL_TEXTURE_CUBE_MAP, m_cubemapId);

        // Set the parameters
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

        // Create textures for the faces
        stbi_set_flip_vertically_on_load(false);

        for (int32_t i = 0; i < 6; ++i) {
            int32_t width, height;
            uint8_t* data = stbi_load(faces[i].c_str(), &width, &height, nullptr, STBI_rgb);

            if (data) {
                glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_RGB8, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
                Logger::Info("Image for skybox with filename {} was successfully created", faces[i]);
            } else {
                Logger::Error("Failed to load image for skybox with filename {}:\n{}", faces[i], stbi_failure_reason());
            }

            stbi_image_free(data);
        }

        Logger::Info("Successfully created skybox");
    }

    void Skybox::Destroy() {
        glDeleteTextures(1, &m_cubemapId);
    }

    const std::array<std::string, 6> Skybox::GetFaces() const {
        return m_faces;
    }

    uint32_t Skybox::GetCubemapId() const {
        return m_cubemapId;
    }
}
