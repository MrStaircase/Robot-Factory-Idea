#pragma once

#include <entt/entt.hpp>

class IEditable{
public:
    virtual void draw(entt::registry&, entt::entity) = 0;
};

