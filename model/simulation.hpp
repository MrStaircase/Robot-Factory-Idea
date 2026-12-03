#pragma once

#include "registry.hpp"
#include "system/system_manager.hpp"
#include "data-contract/data-request.hpp"
#include "draw-contract/event.hpp"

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