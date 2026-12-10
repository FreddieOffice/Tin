#pragma once

#include "Tin/Core/ECS/Entity.hpp"

#include <vector>

namespace Tin::ECS {
    // Base class to allow runtime polymorphism
    class IComponentPool {
    public:
        virtual ~IComponentPool() = default;
        virtual bool Has(Entity entity) const = 0;
        virtual void Remove(Entity entity) = 0;
        virtual void Clear() = 0;
        [[nodiscard]] virtual size_t Size() const = 0;
        [[nodiscard]] virtual const std::vector<Entity>& GetEntities() const = 0;
    };

    template <typename T>
    class ComponentPool : public IComponentPool {
    public:
        [[nodiscard]] bool Has(Entity entity) const override {
            return entity < m_sparse.size() && m_sparse[entity] != NullEntity && m_dense[m_sparse[entity]] == entity;
        }

        template <typename... Args>
        T& Insert(Entity entity, Args&&... args) {
            // Resize sparse if the entity id is greater than its size and fill new values with the tombstone (NullEntity) value
            if (entity >= m_sparse.size()) {
                m_sparse.resize(entity + 1, NullEntity);
            }

            // Avoid duplicates
            if (Has(entity)) {
                m_data[m_sparse[entity]] = T(std::forward<Args>(args)...);
                return m_data[m_sparse[entity]];
            }

            m_data.emplace_back(std::forward<Args>(args)...);
            m_sparse[entity] = m_dense.size();
            m_dense.push_back(entity);

            return m_data.back();
        }

        // Removes data from the dense list and sets the sparse index to the tombstone (NullEntity) value
        void Remove(Entity entity) override {
            if (!Has(entity)) { return; }

            Entity index = m_sparse[entity];
            Entity lastIndex = static_cast<Entity>(m_dense.size()) - 1;

            // Swap and pop
            if (index != lastIndex) {
                m_dense[index] = m_dense[lastIndex];
                m_data[index] = std::move(m_data[lastIndex]);
                m_sparse[m_dense[index]] = index;
            }

            m_dense.pop_back();
            m_data.pop_back();
            m_sparse[entity] = NullEntity;
        }

        // Returns the size of the dense list
        [[nodiscard]] size_t Size() const override {
            return m_dense.size();
        }

        [[nodiscard]] T& Get(Entity entity) {
            return m_data[m_sparse[entity]];
        }

        [[nodiscard]] const T& Get(Entity entity) const {
            return m_data[m_sparse[entity]];
        }

        [[nodiscard]] T* TryGet(Entity entity) {
            return Has(entity) ? &m_data[m_sparse[entity]] : nullptr;
        }

        [[nodiscard]] const T* TryGet(Entity entity) const {
            return Has(entity) ? &m_data[m_sparse[entity]] : nullptr;
        }

        void Clear() override {
            m_sparse.clear();
            m_dense.clear();
            m_data.clear();
        }

        // Returns the dense (entities) list
        [[nodiscard]] const std::vector<Entity>& GetEntities() const {
            return m_dense;
        }

        // Returns the component data list
        [[nodiscard]] const std::vector<T>& GetData() const {
            return m_data;
        }
    private:
        std::vector<Entity> m_sparse; // Mapping
        std::vector<Entity> m_dense; // Packed entity ids
        std::vector<T> m_data; // Component data
    };
}
