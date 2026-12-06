#pragma once

// Basic components: identity component and relationship component

#include "Tin/Core/ECS/Entity.hpp"

#include <string>
#include <vector>

namespace Tin::ECS {
    struct IdentityComponent {
        std::string name = "Object";
        std::string tag = "Default";
    };

    struct RelationshipComponent {
        Entity parent = NullEntity;
        std::vector<Entity> children;
    };
}
