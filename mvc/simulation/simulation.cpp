#include "simulation.hpp"

Simulation::Simulation(SystemManager& system_manager):
    _system_manager(system_manager) {}

SimulationState Simulation::init() {
    return SimulationState::CONTINUE;
}

SimulationState Simulation::event(const Event& event) {
    return SimulationState::CONTINUE;
}

SimulationState Simulation::iterate() {
    return SimulationState::CONTINUE;
}

void Simulation::quit() {}