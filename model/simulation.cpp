#include "simulation.hpp"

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

void Simulation::quit() {
    for (std::unique_ptr<System>& system : _systems){
        system->quit(_registry);
    }
}