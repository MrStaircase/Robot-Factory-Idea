#pragma once

#include "registry.hpp"

class System{
public:
    virtual ~System() = default;
    virtual void init(Registry&) = 0;
    virtual void update(Registry&) = 0;
    virtual void event(Registry&) = 0;
    virtual void quit(Registry&) = 0;
};
