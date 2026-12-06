#pragma once

#include "Tin/Core/ECS/Entity.hpp"

#include <vector>

namespace Tin::ECS {
    // Base class to allow runtime polymorphism
    class ISparseSet {
    public:
        virtual ~ISparseSet() = default;
        virtual bool Has(Entity entity) const = 0;
        virtual void Remove(Entity entity) = 0;
        [[nodiscard]] virtual Entity Size() const = 0;
        [[nodiscard]] virtual const std::vector<Entity>& GetDense() const = 0;
    };

    template <typename T>
    class SparseSet : public ISparseSet {
    public:
        [[nodiscard]] bool Has(Entity entity) const override {
            return entity < m_sparse.size() && m_sparse[entity] != NullEntity && m_dense[m_sparse[entity]] == entity;
        }

        T& Insert(Entity entity, T component) {
            // Resize sparse if the entity id is greater than its size and fill new values with the tombstone (NullEntity) value
            if (entity >= m_sparse.size()) {
                m_sparse.resize(entity + 1, NullEntity);
            }

            // Avoid duplicates
            if (Has(entity)) {
                m_data[m_sparse[entity]] = std::move(component);
                return m_data[m_sparse[entity]];
            }

            m_data.push_back(std::move(component));
            m_sparse[entity] = m_dense.size();
            m_dense.push_back(entity);

            return m_data.back();
        }

        template <typename... Args>
        T& Emplace(Entity entity, Args&&... args) {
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
            Entity lastIndex = m_dense.size() - 1;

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
        [[nodiscard]] Entity Size() const override {
            return static_cast<Entity>(m_dense.size());
        }

        T& Get(Entity entity) {
            return m_data[m_sparse[entity]];
        }

        const T& Get(Entity entity) const {
            return m_data[m_sparse[entity]];
        }

        T* TryGet(Entity entity) {
            return Has(entity) ? &m_data[m_sparse[entity]] : nullptr;
        }

        const T* TryGet(Entity entity) const {
            return Has(entity) ? &m_data[m_sparse[entity]] : nullptr;
        }

        // Returns the dense (entities) list
        [[nodiscard]] const std::vector<Entity>& GetDense() const {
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
