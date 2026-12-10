#pragma once

#include "Tin/Core/ECS/Entity.hpp"
#include "Tin/Core/ECS/ComponentPool.hpp"
#include "Tin/Core/ECS/View.hpp"

#include <memory>
#include <unordered_map>
#include <typeindex>

namespace Tin::ECS {
    // Registry that holds entities and components
    class Registry {
    public:
        Registry() = default;
        ~Registry() = default;

        // Disallow copies
        Registry(const Registry& other) = delete;
        Registry& operator=(const Registry& other) = delete;

        // Allow moving
        Registry(Registry&& other) noexcept = default;
        Registry& operator=(Registry&& other) noexcept = default;

        // Creates an entity and returns its ID
        [[nodiscard]] Entity CreateEntity() {
            return m_nextEntity++;
        }

        // Destroys an entity
        void DestroyEntity(Entity entity) {
            for (auto& pair : m_componentPools) {
                pair.second->Remove(entity);
            }
        }

        // Checks if the entity has a component
        template <typename T>
        [[nodiscard]] bool HasComponent(Entity entity) const {
            auto* pool = GetPool<T>();
            return pool != nullptr && pool->Has(entity);
        }

        // Adds a component to an entity
        template <typename T, typename... Args>
        T& AddComponent(Entity entity, Args&&... args) {
            return GetOrCreatePool<T>().Insert(entity, std::forward<Args>(args)...);
        }

        // Removes a component from an entity
        template <typename T>
        void RemoveComponent(Entity entity) {
            auto* pool = GetPool<T>();
            if (!pool) { return; }
            pool->Remove(entity);
        }

        // Results in undefined behaviour if the entity doesn't have the component
        template <typename T>
        [[nodiscard]] T& GetComponent(Entity entity) {
            return GetPool<T>()->Get(entity);
        }

        // Results in undefined behaviour if the entity doesn't have the component
        template <typename T>
        [[nodiscard]] const T& GetComponent(Entity entity) const {
            return GetPool<T>()->Get(entity);
        }

        // Tries to get a component
        // If it can't, returns nullptr
        template <typename T>
        [[nodiscard]] T* TryGetComponent(Entity entity) {
            auto* pool = GetPool<T>();
            return pool ? pool->TryGet(entity) : nullptr;
        }

        // Tries to get a component
        // If it can't, returns nullptr
        template <typename T>
        [[nodiscard]] const T* TryGetComponent(Entity entity) const {
            auto* pool = GetPool<T>();
            return pool ? pool->TryGet(entity) : nullptr;
        }

        void Clear() {
            for (auto& pair : m_componentPools) {
                pair.second->Clear();
            }

            m_nextEntity = 0;
        }

        // Creates a view
        template <typename... Components>
		[[nodiscard]] View<Components...> CreateView() {
            return View<Components...>(GetPool<Components>()...);
		}
    private:
        uint32_t m_nextEntity = 0;
        std::unordered_map<std::type_index, std::unique_ptr<IComponentPool>> m_componentPools;

        // Helper functions

        // Returns the pool or creates a new one if it doesn't exist
        template <typename T>
        [[nodiscard]] ComponentPool<std::remove_cvref_t<T>>& GetOrCreatePool() {
            using Component = std::remove_cvref_t<T>; // Clean T

            auto [it, inserted] = m_componentPools.try_emplace(std::type_index(typeid(Component)));

            // Create the pool if it doesnt exist
            if (inserted) {
                it->second = std::make_unique<ComponentPool<Component>>();
            }

            // Cast the smart pointer (std::unique_ptr<IComponentPool>) to a reference
            return static_cast<ComponentPool<Component>&>(*it->second);
        }

        // Returns the pool or nullptr if it doesn't exist
        template <typename T>
        [[nodiscard]] ComponentPool<std::remove_cvref_t<T>>* GetPool() {
            using Component = std::remove_cvref_t<T>; // Clean T
            auto it = m_componentPools.find(std::type_index(typeid(Component)));
            return it != m_componentPools.end() ? static_cast<ComponentPool<Component>*>(it->second.get()) : nullptr;
        }

        // Returns the pool or nullptr if it doesn't exist
        template <typename T>
        [[nodiscard]] const ComponentPool<std::remove_cvref_t<T>>* GetPool() const {
            using Component = std::remove_cvref_t<T>; // Clean T
            auto it = m_componentPools.find(std::type_index(typeid(Component)));
            return it != m_componentPools.end() ? static_cast<const ComponentPool<Component>*>(it->second.get()) : nullptr;
        }
    };
}
