#include "Tin/TinPCH.hpp"
#include "Tin/Scene/Scene.hpp"

#include "Tin/Scene/Components/BasicComponents.hpp"
#include "Tin/Scene/Components/LightComponents.hpp"
#include "Tin/Scene/Components/MeshRenderer.hpp"
#include "Tin/Scene/Components/Transform.hpp"

namespace Tin {
    Scene::Scene(const std::string& name, const Shader& basicShader, const Environment& environment) : name(name), m_basicShader(basicShader), environment(environment) {}

    void Scene::Render(Renderer& renderer, const Camera& camera) {
        renderer.SetClearColor(environment.solidColor);
        renderer.Clear();

        // Loop through every light (only directional light for now)
        ECS::View lightView = m_registry.CreateView<Transform, DirectionalLight>();
        lightView.Each([&](Transform& transform, DirectionalLight& light) {
            // Skip inactive lights
            if (!light.isActive) { return; }

            // Set uniforms
            renderer.frameUniforms.camPosition = camera.position;
            renderer.frameUniforms.ambient = environment.ambient;
            renderer.frameUniforms.lightIntensity = light.intensity;
            renderer.frameUniforms.lightDirection = transform.GetForward();
            renderer.frameUniforms.lightColor = light.color;
        });

        // Loop through every mesh
        ECS::View renderView = m_registry.CreateView<Transform, MeshRenderer>();
        renderView.Each([&](Transform& transform, MeshRenderer& meshRenderer) {
            // Skip invisible meshes
            if (!meshRenderer.isVisible) { return; }
            if (!meshRenderer.meshAsset || !meshRenderer.material) { return; }

            // Submit meshes to the renderer
            renderer.Submit(*meshRenderer.meshAsset, *meshRenderer.material, transform.GetModelMatrix(), m_basicShader);
        });

        // Submit the skybox last (if the sky type is skybox)
        /*if (environment.type == SkyType::Skybox) {
            renderer.RenderSkybox();
        }*/
    }

    void Scene::Destroy() {
        m_registry.Clear();
    }

    Entity Scene::CreateEntity(const std::string& name) {
        Entity entity = m_registry.CreateEntity();

        // Add basic components
        m_registry.AddComponent<IdentityComponent>(entity, name);
        m_registry.AddComponent<RelationshipComponent>(entity);

        return entity;
    }

    void Scene::DestroyEntity(Entity entity) {
        if (m_registry.HasComponent<RelationshipComponent>(entity)) {
            RelationshipComponent& entityRel = m_registry.GetComponent<RelationshipComponent>(entity);

            if (entityRel.parent != NullEntity && m_registry.HasComponent<RelationshipComponent>(entityRel.parent)) {
                // Remove entity from the children list of its parent
                RelationshipComponent& parentRel = m_registry.GetComponent<RelationshipComponent>(entityRel.parent);
                std::erase(parentRel.children, entity);
            }

            // Remove its children
            std::vector<Entity> entityChildren = entityRel.children;
            for (Entity child : entityChildren) {
                m_registry.GetComponent<RelationshipComponent>(child).parent = NullEntity;
                DestroyEntity(child);
            }
        }

        m_registry.DestroyEntity(entity);
    }

    bool Scene::IsDescendant(Entity entity, Entity possibleAncestor) {
        // An entity can't be its own descendant, and invalid entities can't be descendants
        if (entity == possibleAncestor || entity == NullEntity || possibleAncestor == NullEntity) { return false; }
        // If it has no relationship component, it has no parent
        if (!m_registry.HasComponent<RelationshipComponent>(entity)) { return false; }

        Entity currentParent = m_registry.GetComponent<RelationshipComponent>(entity).parent;

        // Walk up the hierarchy
        while (currentParent != NullEntity) {
            if (currentParent == possibleAncestor) { return true; }
            if (!m_registry.HasComponent<RelationshipComponent>(currentParent)) { break; }

            // Go up one level
            currentParent = m_registry.GetComponent<RelationshipComponent>(currentParent).parent;
        }

        return false;
    }

    void Scene::SetParent(Entity entity, Entity newParent) {
        if (entity == NullEntity || entity == newParent) { return; }
        if (newParent != NullEntity && IsDescendant(newParent, entity)) { return; }

        // Check if entity and new parent both have relationship component
        if (!m_registry.HasComponent<RelationshipComponent>(entity)) {
            m_registry.AddComponent<RelationshipComponent>(entity);
        }

        if (newParent != NullEntity && !m_registry.HasComponent<RelationshipComponent>(newParent)) {
            m_registry.AddComponent<RelationshipComponent>(newParent);
        }

        RelationshipComponent& childRel = m_registry.GetComponent<RelationshipComponent>(entity);

        // Do nothing if it has the same parent already
        if (childRel.parent == newParent) { return; }

        // Check if it already has a parent and remove it from the children list of the old parent if it does
        if (m_registry.HasComponent<RelationshipComponent>(childRel.parent)) {
            RelationshipComponent& oldParentRel = m_registry.GetComponent<RelationshipComponent>(childRel.parent);
            std::erase(oldParentRel.children, entity);
        }

        // Set new parent
        childRel.parent = newParent;
        // Add entity to the children list of new parent
        if (newParent != NullEntity) {
            m_registry.GetComponent<RelationshipComponent>(newParent).children.push_back(entity);
        }
    }

    ECS::Registry& Scene::GetRegistry() {
        return m_registry;
    }
}
