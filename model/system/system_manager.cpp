#include "system_manager.hpp"

#include "system/pathfinder_system.hpp"
#include "system/movement_system.hpp"

SystemManager::SystemManager(){
    _systems.push_back(std::make_unique<PathfinderSystem>());
    _systems.push_back(std::make_unique<MovementSystem>());
}

std::vector<std::unique_ptr<System>>& SystemManager::systems(){
    return _systems;
}

const std::vector<std::unique_ptr<System>>& SystemManager::systems() const {
    return _systems;
}