#include "system_manager.hpp"

std::vector<System>& SystemManager::systems(){
    return _systems;
}

const std::vector<System>& SystemManager::systems() const {
    return _systems;
}

void SystemManager::register_systems(){
    //_systems.push_back(PathFindingSystem);
}