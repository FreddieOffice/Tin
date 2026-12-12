#pragma once

#include "Tin/Core/ECS/Registry.hpp"

#include "Tin/Renderer/Objects/Camera.hpp"
#include "Tin/Renderer/Renderer.hpp"

#include <vector>

namespace Tin {
    enum class SkyType {
        Skybox,
        SolidColor
    };

    struct Environment {
        // Sky

        SkyType type;
        std::vector<std::string> skyboxFaces;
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
        Entity CreateEntity(const std::string& name = "Object");
        // Destroys an entity
        void DestroyEntity(Entity entity);

        // Checks if an entity is a descendant of another entity
        [[nodiscard]] bool IsDescendant(Entity entity, Entity possibleAncestor);
        // Sets the parent of an entity
        void SetParent(Entity entity, Entity newParent);

        // Returns the ECS registry
        ECS::Registry& GetRegistry();
    private:
        ECS::Registry m_registry;
        Shader m_basicShader;
    };
}
