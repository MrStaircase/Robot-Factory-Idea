#include "simulation.hpp"

Simulation::Simulation(SystemManager& system_manager):
    _system_manager(system_manager) {}

SimulationState Simulation::init() {
    for (std::unique_ptr<System>& system : _system_manager.systems()){
        system->init(registry);
    }
    return SimulationState::CONTINUE;
}

SimulationState Simulation::event(const Event& event) {
    for (std::unique_ptr<System>& system : _system_manager.systems()){
        system->event(registry, event);
    }
    return SimulationState::CONTINUE;
}

SimulationState Simulation::iterate() {
    for (std::unique_ptr<System>& system : _system_manager.systems()){
        system->iterate(registry);
    }
    return SimulationState::CONTINUE;
}

void Simulation::quit() {
    for (std::unique_ptr<System>& system : _system_manager.systems()){
        system->quit(registry);
    }
}