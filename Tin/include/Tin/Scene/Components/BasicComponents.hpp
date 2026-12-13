#pragma once

// Basic components: identity component and relationship component

#include "entt/entt.hpp"

#include <string>
#include <vector>

namespace Tin {
    struct IdentityComponent {
        std::string name = "Object";
        std::string tag = "Default";
    };

    struct RelationshipComponent {
        entt::entity parent = entt::null;
        std::vector<entt::entity> children;
    };
}
