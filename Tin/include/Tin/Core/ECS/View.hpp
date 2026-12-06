#pragma once

#include "Tin/Core/ECS/SparseSet.hpp"

#include <tuple>

namespace Tin::ECS {
    template <typename... Components>
    class View {
    public:
        explicit View(SparseSet<Components>*... pools) : m_pools(pools...) {
            // If pools are missing then leave m_smallestEntities as nullptr
            if (((pools == nullptr) || ...)) { return; }

            // Find smallest pool
            uint32_t minSize = NullEntity;
            auto checkSize = [&](const auto* pool) {
                if (pool->Size() < minSize) {
                    minSize = pool->Size();
                    m_smallestEntities = &pool->GetDense();
                }
            };
            (checkSize(pools), ...);
        }

        template <typename Func>
        void Each(Func&& func) const {
            if (!m_smallestEntities) { return; }

            // Iterate backwards so removing the current entity is safe
            for (uint32_t i = static_cast<uint32_t>(m_smallestEntities->size()); i > 0; --i) {
                Entity entity = (*m_smallestEntities)[i - 1];

                std::apply([&](auto*... pools) {
                    if ((pools->Has(entity) && ...)) {
                        func(entity, pools->Get(entity)...);
                    }
                }, m_pools);
            }
        }
    private:
        std::tuple<SparseSet<Components>*...> m_pools;
        const std::vector<Entity>* m_smallestEntities = nullptr;
    };
}
