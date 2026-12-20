#include "Tin/TinPCH.hpp"
#include "Tin/Renderer/Renderer.hpp"

#include "stb/stb_image_write.h"

namespace Tin {
    namespace {
        // Cube vertices for skybox
        constexpr std::array<float, 108> skyboxVertices = {
            -1.0f,  1.0f, -1.0f,
            -1.0f, -1.0f, -1.0f,
             1.0f, -1.0f, -1.0f,
             1.0f, -1.0f, -1.0f,
             1.0f,  1.0f, -1.0f,
            -1.0f,  1.0f, -1.0f,

            -1.0f, -1.0f,  1.0f,
            -1.0f, -1.0f, -1.0f,
            -1.0f,  1.0f, -1.0f,
            -1.0f,  1.0f, -1.0f,
            -1.0f,  1.0f,  1.0f,
            -1.0f, -1.0f,  1.0f,

             1.0f, -1.0f, -1.0f,
             1.0f, -1.0f,  1.0f,
             1.0f,  1.0f,  1.0f,
             1.0f,  1.0f,  1.0f,
             1.0f,  1.0f, -1.0f,
             1.0f, -1.0f, -1.0f,

            -1.0f, -1.0f,  1.0f,
            -1.0f,  1.0f,  1.0f,
             1.0f,  1.0f,  1.0f,
             1.0f,  1.0f,  1.0f,
             1.0f, -1.0f,  1.0f,
            -1.0f, -1.0f,  1.0f,

            -1.0f,  1.0f, -1.0f,
             1.0f,  1.0f, -1.0f,
             1.0f,  1.0f,  1.0f,
             1.0f,  1.0f,  1.0f,
            -1.0f,  1.0f,  1.0f,
            -1.0f,  1.0f, -1.0f,

            -1.0f, -1.0f, -1.0f,
            -1.0f, -1.0f,  1.0f,
             1.0f, -1.0f, -1.0f,
             1.0f, -1.0f, -1.0f,
            -1.0f, -1.0f,  1.0f,
             1.0f, -1.0f,  1.0f
        };

        const std::string skyboxVertShader = R"(
            #version 460 core
            layout (location = 0) in vec3 aPos;

            out vec3 TexCoords;

            uniform mat4 u_camProjection;
            uniform mat4 u_camView;

            void main() {
                TexCoords = aPos;
                vec4 pos = u_camProjection * u_camView * vec4(aPos, 1.0);
                gl_Position = pos.xyww;
            }
        )";

        const std::string skyboxFragShader = R"(
            #version 460 core
            out vec4 FragColor;

            in vec3 TexCoords;

            uniform samplerCube u_skybox;

            void main() {
                FragColor = texture(u_skybox, TexCoords);
            }
        )";
    }

    Renderer::Renderer() : m_skyboxShader(skyboxVertShader, skyboxFragShader) {
        // Set up some OpenGL stuff
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

        // Enable essentials
        glEnable(GL_DEPTH_TEST);
        glEnable(GL_TEXTURE_CUBE_MAP_SEAMLESS);

        // Enable face culling
        glEnable(GL_CULL_FACE);
        glCullFace(GL_BACK);
        glFrontFace(GL_CCW);

        // Create skybox cube mesh
        glGenVertexArrays(1, &m_skyboxVao);
        glGenBuffers(1, &m_skyboxVbo);

        glBindVertexArray(m_skyboxVao);
        glBindBuffer(GL_ARRAY_BUFFER, m_skyboxVbo);

        glBufferData(GL_ARRAY_BUFFER, skyboxVertices.size() * sizeof(float), skyboxVertices.data(), GL_STATIC_DRAW);

        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
    }

    Renderer::~Renderer() {
        glDeleteVertexArrays(1, &m_skyboxVao);
        glDeleteBuffers(1, &m_skyboxVbo);
        m_skyboxShader.Destroy();
        m_skybox->Destroy();
    }

    void Renderer::Clear() const {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }

    void Renderer::SaveScreenshot(const std::string& filename, const glm::ivec2& position, const glm::ivec2& size) const {
        std::vector<uint8_t> pixelData(size.x * size.y * 3);
        int32_t packAlignment;

        glGetIntegerv(GL_PACK_ALIGNMENT, &packAlignment);
        if (packAlignment != 1) {
            glPixelStorei(GL_PACK_ALIGNMENT, 1);
        }

        // Get the pixel data
        glReadPixels(position.x, position.y, size.x, size.y, GL_RGB, GL_UNSIGNED_BYTE, pixelData.data());

        if (packAlignment != 1) {
            glPixelStorei(GL_PACK_ALIGNMENT, packAlignment);
        }

        // Save the image
        stbi_flip_vertically_on_write(true);
        int32_t result = stbi_write_png(filename.c_str(), size.x, size.y, 3, pixelData.data(), size.x * 3);

        if (result == 0) {
			Logger::Error("Failed to capture to {}", filename);
		} else {
            Logger::Info("Successfully saved a capture to {}", filename);
		}
    }

    void Renderer::BeginScene(const Camera& camera) {
        m_viewData.projectionMatrix = camera.GetProjectionMatrix();
        m_viewData.viewMatrix = camera.GetViewMatrix();
        m_viewData.camPosition = camera.position;
        m_drawCalls = 0;
        m_triangles = 0;
    }

    void Renderer::Submit(Mesh& mesh, Material& material, const glm::mat4& transform, Shader& shader) {
        m_commandQueue.emplace_back(&mesh, &material, transform, &shader);
    }

    void Renderer::EndScene() {
        // Sort by shader and material
        std::ranges::sort(m_commandQueue, {}, [](const RenderPacket& p) {
            return std::tie(p.shader, p.material);
        });

        Shader* currentShader = nullptr;
        Material* currentMaterial = nullptr;

        for (auto& cmd : m_commandQueue) {
            // Use shader
            if (cmd.shader != currentShader) {
                currentShader = cmd.shader;
                currentShader->Use();

                // Setting camera uniforms
                currentShader->SetUniformMat4("u_camProjection", m_viewData.projectionMatrix);
                currentShader->SetUniformMat4("u_camView", m_viewData.viewMatrix);
                currentShader->SetUniformVec3("u_camPosition", m_viewData.camPosition);

                // Lighting uniforms
                currentShader->SetUniformVec3("u_ambient", m_frameUniforms.ambient);
                currentShader->SetUniformFloat("u_lightIntensity", m_frameUniforms.lightIntensity);
                currentShader->SetUniformVec3("u_lightDirection", m_frameUniforms.lightDirection);
                currentShader->SetUniformVec3("u_lightColor", m_frameUniforms.lightColor);

                // Fog uniforms
                currentShader->SetUniformInt("u_fog.useFog", m_frameUniforms.fog.useFog);
                currentShader->SetUniformVec3("u_fog.color", m_frameUniforms.fog.color);
                currentShader->SetUniformFloat("u_fog.start", m_frameUniforms.fog.start);
                currentShader->SetUniformFloat("u_fog.end", m_frameUniforms.fog.end);
            }

            // Bind material
            if (cmd.material != currentMaterial) {
                currentMaterial = cmd.material;
                currentMaterial->Bind(*currentShader);
            }

            // Render the mesh
            glBindVertexArray(cmd.mesh->GetVao());
            currentShader->SetUniformMat4("u_model", cmd.transform);
		    glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(cmd.mesh->GetIndicesCount()), GL_UNSIGNED_INT, nullptr);

            ++m_drawCalls;
            m_triangles += static_cast<uint32_t>(cmd.mesh->GetIndicesCount()) / 3;
        }

        m_commandQueue.clear();
    }

    void Renderer::SetClearColor(const Color& clearColor) const {
        glClearColor(clearColor.r, clearColor.g, clearColor.b, clearColor.a);
    }

    void Renderer::SetViewportSize(const glm::ivec2& size) const {
        glViewport(0, 0, size.x, size.y);
    }

    void Renderer::SetFrameUniforms(const FrameUniforms& frameUniforms) {
        m_frameUniforms = frameUniforms;
    }

    void Renderer::SetSkybox(std::shared_ptr<Skybox> skybox) {
        m_skybox = std::move(skybox);
    }

    std::shared_ptr<Skybox> Renderer::GetSkybox() const {
        return m_skybox;
    }

    void Renderer::RemoveSkybox() {
        if (m_skybox) { m_skybox = nullptr; }
    }

    void Renderer::RenderSkybox() {
        if (!m_skybox) { return; }

        glDepthFunc(GL_LEQUAL);

        m_skyboxShader.Use();
        m_skyboxShader.SetUniformMat4("u_camProjection", m_viewData.projectionMatrix);
        m_skyboxShader.SetUniformMat4("u_camView", glm::mat4(glm::mat3(m_viewData.viewMatrix))); // Remove translation

        // Bind the cubemap
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_CUBE_MAP, m_skybox->GetCubemapId());

        // Render the skybox cube
        glBindVertexArray(m_skyboxVao);
        glDrawArrays(GL_TRIANGLES, 0, 36);

        glDepthFunc(GL_LESS);

        // Add an additional draw call and 12 triangles (which is how many triangles a cube has) for the skybox
        ++m_drawCalls;
        m_triangles += 12;
    }

    uint32_t Renderer::GetDrawCalls() const {
        return m_drawCalls;
    }

    uint32_t Renderer::GetTriangleCount() const {
        return m_triangles;
    }
}
