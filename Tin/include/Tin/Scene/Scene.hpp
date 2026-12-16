#pragma once

#include "Tin/Renderer/Objects/Camera.hpp"
#include "Tin/Renderer/Renderer.hpp"

#include "entt/entt.hpp"

#include <array>

namespace Tin {
    enum class SkyType {
        Skybox,
        SolidColor
    };

    struct Environment {
        // Sky

        SkyType type;
        std::array<std::string, 6> skyboxFaces;
        Color solidColor;

        // Lighting

        glm::vec3 ambient = glm::vec3(0.2f, 0.2f, 0.2f);
    };

    class Scene {
    public:
        std::string name;
        Environment environment;

        Scene(const std::string& name, const Shader& basicShader, const Environment& environment);

        // On render
        void Render(Renderer& renderer, const Camera& camera);
        // Destroys the scene and everything in it
        void Destroy();

        // Creates an entity
        // Optional name parameter (default is "Object")
        entt::entity CreateEntity(const std::string& name = "Object");
        // Destroys an entity
        void DestroyEntity(entt::entity entity);

        // Checks if an entity is a descendant of another entity
        [[nodiscard]] bool IsDescendant(entt::entity entity, entt::entity possibleAncestor);
        // Sets the parent of an entity
        void SetParent(entt::entity entity, entt::entity newParent);

        // Returns the EnTT ECS registry
        [[nodiscard]] entt::registry& GetRegistry();
    private:
        entt::registry m_registry;
        Shader m_basicShader;
    };
}
