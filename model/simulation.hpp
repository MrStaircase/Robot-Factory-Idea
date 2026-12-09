#pragma once

#include <entt/entt.hpp>
#include "system/system.hpp"
#include "data-request.hpp"
#include "event.hpp"

enum class SimulationState{CONTINUE, QUIT, FAILURE};

class Simulation{
public:
private:
    entt::registry _registry;
    std::vector<std::unique_ptr<System>> _systems;
    
public:
    DataRequest data_request = DataRequest::NONE;

    Simulation();
    
    SimulationState init();
    SimulationState event(const Event&);
    SimulationState iterate();

    entt::registry& registry();
    const entt::registry& registry() const;
};