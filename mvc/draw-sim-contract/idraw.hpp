#pragma once

#include <vector>
#include "../simulation/registry.hpp"
#include "event.hpp"

class IDraw{
public:
    virtual ~IDraw() = default;
    virtual void draw(const Registry&) = 0;
    virtual const std::vector<Event> get_events() = 0;
};