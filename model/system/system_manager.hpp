#pragma once

#include "system.hpp"
#include <vector>
#include <memory>

class SystemManager{
    std::vector<std::unique_ptr<System>> _systems;
public:
    SystemManager();
    std::vector<std::unique_ptr<System>>& systems();
    const std::vector<std::unique_ptr<System>>& systems() const;
};
