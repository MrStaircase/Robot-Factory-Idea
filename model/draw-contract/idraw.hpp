#pragma once

#include <vector>
#include <entt/entt.hpp>
#include "event.hpp"

class IDraw{
public:
    virtual ~IDraw() = default;
    virtual void draw(entt::registry&) = 0;
    virtual const std::vector<Event> get_events() = 0;
};