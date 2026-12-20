#include "Tin/TinPCH.hpp"
#include "Tin/Scene/Scene.hpp"

#include "Tin/Scene/Components/BasicComponents.hpp"
#include "Tin/Scene/Components/LightComponents.hpp"
#include "Tin/Scene/Components/MeshRenderer.hpp"
#include "Tin/Scene/Components/Transform.hpp"

namespace Tin {
    Scene::Scene(const std::string& name, const Shader& basicShader, const Environment& environment) : name(name), m_basicShader(basicShader), environment(environment) {}

    void Scene::Render(Renderer& renderer) {
        renderer.SetClearColor(environment.solidColor);
        renderer.Clear();

        FrameUniforms frameUniforms{};

        // Loop through every light (only directional light for now)
        m_registry.view<Transform, DirectionalLight>().each([&](Transform& transform, DirectionalLight& light) {
            // Skip inactive lights
            if (!light.isActive) { return; }

            // Set uniforms
            frameUniforms.ambient = environment.ambient;
            frameUniforms.lightIntensity = light.intensity;
            frameUniforms.lightDirection = transform.GetForward();
            frameUniforms.lightColor = light.color;
        });

        // Loop through every mesh
        m_registry.view<Transform, MeshRenderer>().each([&](Transform& transform, MeshRenderer& meshRenderer) {
            // Skip invisible meshes
            if (!meshRenderer.isVisible) { return; }
            if (!meshRenderer.meshAsset || !meshRenderer.material) { return; }

            // Submit meshes to the renderer
            renderer.Submit(*meshRenderer.meshAsset, *meshRenderer.material, transform.GetModelMatrix(), m_basicShader);
        });

        // Set fog uniforms
        frameUniforms.fog.useFog = environment.fog.useFog;
        frameUniforms.fog.color = environment.fog.color;
        frameUniforms.fog.start = environment.fog.start;
        frameUniforms.fog.end = environment.fog.end;

        renderer.SetFrameUniforms(frameUniforms);

        // Submit the skybox last (if the sky type is skybox)
        /*if (environment.type == SkyType::Skybox) {
            renderer.RenderSkybox();
        }*/
    }

    void Scene::Destroy() {
        m_registry.clear();
    }

    entt::entity Scene::CreateEntity(const std::string& name) {
        entt::entity entity = m_registry.create();

        // Add basic components
        m_registry.emplace<IdentityComponent>(entity, name);
        m_registry.emplace<RelationshipComponent>(entity);

        return entity;
    }

    void Scene::DestroyEntity(entt::entity entity) {
        if (m_registry.all_of<RelationshipComponent>(entity)) {
            RelationshipComponent& entityRel = m_registry.get<RelationshipComponent>(entity);

            if (entityRel.parent != entt::null && m_registry.all_of<RelationshipComponent>(entityRel.parent)) {
                // Remove entity from the children list of its parent
                RelationshipComponent& parentRel = m_registry.get<RelationshipComponent>(entityRel.parent);
                std::erase(parentRel.children, entity);
            }

            // Remove its children
            std::vector<entt::entity> entityChildren = entityRel.children;
            for (entt::entity child : entityChildren) {
                m_registry.get<RelationshipComponent>(child).parent = entt::null;
                DestroyEntity(child);
            }
        }

        m_registry.destroy(entity);
    }

    bool Scene::IsDescendant(entt::entity entity, entt::entity possibleAncestor) {
        // An entity can't be its own descendant, and invalid entities can't be descendants
        if (entity == possibleAncestor || entity == entt::null || possibleAncestor == entt::null) { return false; }
        // If it has no relationship component, it has no parent
        if (!m_registry.all_of<RelationshipComponent>(entity)) { return false; }

        entt::entity currentParent = m_registry.get<RelationshipComponent>(entity).parent;

        // Walk up the hierarchy
        while (currentParent != entt::null) {
            if (currentParent == possibleAncestor) { return true; }
            if (!m_registry.all_of<RelationshipComponent>(currentParent)) { break; }

            // Go up one level
            currentParent = m_registry.get<RelationshipComponent>(currentParent).parent;
        }

        return false;
    }

    void Scene::SetParent(entt::entity entity, entt::entity newParent) {
        if (entity == entt::null || entity == newParent) { return; }
        if (newParent != entt::null && IsDescendant(newParent, entity)) { return; }

        // Check if entity and new parent both have relationship component
        if (!m_registry.all_of<RelationshipComponent>(entity)) {
            m_registry.emplace<RelationshipComponent>(entity);
        }

        if (newParent != entt::null && !m_registry.all_of<RelationshipComponent>(newParent)) {
            m_registry.emplace<RelationshipComponent>(newParent);
        }

        RelationshipComponent& childRel = m_registry.get<RelationshipComponent>(entity);

        // Do nothing if it has the same parent already
        if (childRel.parent == newParent) { return; }

        // Check if it already has a parent and remove it from the children list of the old parent if it does
        if (m_registry.all_of<RelationshipComponent>(childRel.parent)) {
            RelationshipComponent& oldParentRel = m_registry.get<RelationshipComponent>(childRel.parent);
            std::erase(oldParentRel.children, entity);
        }

        // Set new parent
        childRel.parent = newParent;
        // Add entity to the children list of new parent
        if (newParent != entt::null) {
            m_registry.get<RelationshipComponent>(newParent).children.push_back(entity);
        }
    }

    entt::registry& Scene::GetRegistry() {
        return m_registry;
    }
}
