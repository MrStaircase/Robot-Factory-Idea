#pragma once

#include "../simulation/simulation.hpp"
#include "data-request.hpp"

class IData{
    public:
    virtual ~IData() = default;
    virtual bool load(Registry&) = 0;
    virtual void save(const Registry&) = 0;
};