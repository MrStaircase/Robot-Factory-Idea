#pragma once

#include "simulation/registry.hpp"

class IData{
    public:
    virtual ~IData() = default;
    virtual void save(const Registry&, const std::string&) = 0;
    virtual bool load(Registry&, const std::string&) = 0;
};