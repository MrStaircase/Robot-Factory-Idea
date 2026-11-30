#pragma once

#include <vector>
#include "../data-sim-contract/idata.hpp"


class Registry{};

class Event{};
class IDraw{
public:
    virtual ~IDraw() = default;
    virtual void draw(const Registry&) = 0;
    virtual std::vector<Event> get_events() = 0;
};

class SystemManager{};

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