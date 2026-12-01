#pragma once

#include "system.hpp"
#include <vector>

class SystemManager{
    std::vector<System> _systems;
public:
    std::vector<System>& systems();
    const std::vector<System>& systems() const;
    void register_systems();
};
