#include "simulation.hpp"

#include "system/pathfinder_system.hpp"
#include "system/movement_system.hpp"
#include "system/program_system.hpp"

Simulation::Simulation(){
    _systems.push_back(std::make_unique<PathfinderSystem>());
    _systems.push_back(std::make_unique<MovementSystem>());
    _systems.push_back(std::make_unique<ProgramSystem>());
}

SimulationState Simulation::init() {
    for (std::unique_ptr<System>& system : _systems){
        system->init(_registry);
    }
    return SimulationState::CONTINUE;
}

SimulationState Simulation::event(const Event& event) {
    for (std::unique_ptr<System>& system : _systems){
        system->event(_registry, event);
    }
    return SimulationState::CONTINUE;
}

SimulationState Simulation::iterate() {
    for (std::unique_ptr<System>& system : _systems){
        system->iterate(_registry);
    }
    return SimulationState::CONTINUE;
}

entt::registry& Simulation::registry() {
    return _registry;
}

const entt::registry& Simulation::registry() const {
    return _registry;
}
