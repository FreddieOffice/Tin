#pragma once

#include "Tin/Renderer/Renderer.hpp"

#include "entt/entt.hpp"

#include <array>

namespace Tin {
    class Scene {
    public:
        std::string name;
        Environment environment;

        Scene(const std::string& name, const Shader& basicShader, const Environment& environment);

        // On render
        void Render(Renderer& renderer);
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
