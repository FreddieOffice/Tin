#pragma once

#include "Tin/Core/ECS/ComponentPool.hpp"

#include <tuple>

namespace Tin::ECS {
    template <typename... Components>
    class View {
    public:
        explicit View(ComponentPool<Components>*... pools) : m_pools(pools...) {
            // If pools are missing then leave m_smallestEntities as nullptr
            if (((pools == nullptr) || ...)) { return; }

            // Find smallest pool
            Entity minSize = NullEntity;
            auto checkSize = [&](const auto* pool) {
                if (pool->Size() < minSize) {
                    minSize = pool->Size();
                    m_smallestEntities = &pool->GetEntities();
                }
            };
            (checkSize(pools), ...);
        }

        // Execute a function for every entity in the view
        template <typename Func>
        void Each(Func&& func) {
            if (!m_smallestEntities) { return; }

            std::apply([&](auto*... pools) {
                if ((!pools || ...)) { return; }

                // Iterate backwards so that removing the current entity is safe
                for (size_t i = m_smallestEntities->size(); i > 0; --i) {
                    Entity entity = (*m_smallestEntities)[i - 1];

                    if (((&pools->GetEntities() == m_smallestEntities || pools->Has(entity)) && ...)) {
                        // (Entity entity, Component& one, Component& two, ...) branch
                        if constexpr (std::is_invocable_v<Func, Entity, Components&...>) {
                            func(entity, pools->Get(entity)...);
                        // (Component& one, Component& two, ...) branch
                        } else if constexpr (std::is_invocable_v<Func, Components&...>) {
                            func(pools->Get(entity)...);
                        }
                    }
                }
            }, m_pools);
        }
    private:
        std::tuple<ComponentPool<Components>*...> m_pools;
        const std::vector<Entity>* m_smallestEntities = nullptr;
    };
}
