#pragma once

#include "Tin/Core/Window/Window.hpp"
#include "Tin/Core/Math/Color.hpp"

#include "Tin/Renderer/Objects/Camera.hpp"
#include "Tin/Renderer/Objects/Mesh.hpp"
#include "Tin/Renderer/Objects/Skybox.hpp"

#include "Tin/Renderer/Resources/Material.hpp"
#include "Tin/Renderer/Resources/Shader.hpp"

#include "Tin/Scene/Environment.hpp"

#include "glm/glm.hpp"

#include <string>

namespace Tin {
    struct RenderPacket {
        Mesh* mesh;
        Material* material;
        glm::mat4 transform;
        Shader* shader;
    };

    struct ViewData {
        glm::mat4 projectionMatrix;
        glm::mat4 viewMatrix;
        glm::vec3 camPosition;
    };

    struct FrameUniforms {
        Fog fog;
        glm::vec3 lightDirection;
        glm::vec3 lightColor;
        glm::vec3 ambient;
        float lightIntensity;
    };

    class Renderer {
    public:
        Renderer();
        ~Renderer();

        // Clears the color, depth and stencil buffers
        void Clear() const;
        // Captures an area and writes it to an image
        void SaveScreenshot(const std::string& filename, const glm::ivec2& position, const glm::ivec2& size) const;

        // Begins a scene
        void BeginScene(const Camera& camera);
        // Submit geometry
        void Submit(Mesh& mesh, Material& material, const glm::mat4& transform, Shader& shader);
        // Sorts render command queue so its optimized, draws then flushes the command queue
        void EndScene();

        // Sets the clear color
        void SetClearColor(const Color& clearColor) const;
        // Sets the OpenGL viewport size
        void SetViewportSize(const glm::ivec2& size) const;
        void SetFrameUniforms(const FrameUniforms& frameUniforms);

        // Sets the skybox
        void SetSkybox(std::shared_ptr<Skybox> skybox);
        // Returns the skybox
        [[nodiscard]] std::shared_ptr<Skybox> GetSkybox() const;
        // Removes the skybox
        void RemoveSkybox();
        // Renders the skybox
        void RenderSkybox();

        // Returns the current amount of draw calls
        [[nodiscard]] uint32_t GetDrawCalls() const;
        // Returns the current amount of triangles being rendered
        [[nodiscard]] uint32_t GetTriangleCount() const;
    private:
        // Render queue
        std::vector<RenderPacket> m_commandQueue;
        ViewData m_viewData{};
        FrameUniforms m_frameUniforms{};
        uint32_t m_drawCalls = 0;
        uint32_t m_triangles = 0;

        // Skybox related
        uint32_t m_skyboxVao = 0;
        uint32_t m_skyboxVbo = 0;
        Shader m_skyboxShader;
        std::shared_ptr<Skybox> m_skybox = nullptr;
    };
}
