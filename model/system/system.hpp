#pragma once

#include <entt/entt.hpp>
#include "draw-contract/event.hpp"

class System{
public:
    virtual ~System() = default;
    virtual void init(entt::registry&) = 0;
    virtual void iterate(entt::registry&) = 0;
    virtual void event(entt::registry&, const Event&) = 0;
    virtual void quit(entt::registry&) = 0;
};
