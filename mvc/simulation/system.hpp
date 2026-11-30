#pragma once

#include "registry.hpp"
#include "draw-sim-contract/event.hpp"

class System{
public:
    virtual ~System() = default;
    virtual void init(Registry&) = 0;
    virtual void iterate(Registry&) = 0;
    virtual void event(Registry&, const Event&) = 0;
    virtual void quit(Registry&) = 0;
};
