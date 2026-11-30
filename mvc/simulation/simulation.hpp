#pragma once

#include "registry.hpp"
#include "system_manager.hpp"
#include "../data-sim-contract/data-request.hpp"
#include "../draw-sim-contract/event.hpp"

enum class SimulationState{CONTINUE, QUIT, FAILURE};

class Simulation{
private:
    SystemManager& _system_manager;
    
public:
    Registry registry;
    DataRequest data_request = DataRequest::NONE;

    Simulation(SystemManager&);
    
    SimulationState init();
    SimulationState event(const Event&);
    SimulationState iterate();

    void quit();
};