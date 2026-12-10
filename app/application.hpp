#pragma once

#include "simulation.hpp"
#include "data-contract/idata.hpp"
#include "draw-contract/idraw.hpp"
#include "core/timer.hpp"

#include "example_registry.hpp"

namespace{
    constexpr int MILLISECOND_IN_SECOND = 1000;
    constexpr int UPDATES_PER_SECOND = 5;
    constexpr int UPDATE_TIME = MILLISECOND_IN_SECOND / UPDATES_PER_SECOND;
    constexpr int FRAME_RATE_PER_SECOND = 60;
    constexpr int FRAME_TIME = MILLISECOND_IN_SECOND / FRAME_RATE_PER_SECOND;
}

class Application{
private:
    IData& _data;
    IDraw& _draw;
    Simulation& _simulation;
    Timer _frame_rate;
    Timer _update_rate;

public:
    Application(IData& data, IDraw& draw, Simulation& simulation):
        _data(data), _draw(draw), _simulation(simulation)
    {
        Timer::type current = Timer::get_current();
        _frame_rate.initialize(current);
        _update_rate.initialize(current);
    }

    SimulationState iterate(){
        SimulationState state = SimulationState::CONTINUE;
        
        state = _simulation.iterate();

        if (state != SimulationState::CONTINUE) return state;

        if (_simulation.data_request == DataRequest::LOAD){
            _data.load(_simulation.registry(), "temp_save.json");
        }

        if (_simulation.data_request == DataRequest::SAVE){
            _data.save(_simulation.registry(), "temp_save.json");
        }

        return state;
    }

    SimulationState frame(){
        SimulationState state = SimulationState::CONTINUE;

        for (const Event& event : _draw.get_events()){
            if (event.type == EventType::QUIT) return SimulationState::QUIT;

            state = _simulation.event(event);

            if (state != SimulationState::CONTINUE) return state;
        }    
        
        _draw.draw(_simulation.registry());

        return state;
    }

    void run() {
        SimulationState state = _simulation.init();

        fill_example_registry(_simulation.registry());

        while (state == SimulationState::CONTINUE){
            Timer::type current = Timer::get_current();
            while (
                _frame_rate.check_trigger(current, FRAME_TIME)
                && state == SimulationState::CONTINUE
            ){
                state = frame();
            }
    
            while (
                _update_rate.check_trigger(current, UPDATE_TIME)
                && state == SimulationState::CONTINUE
            ){
                state = iterate();
            }
        }
    }
};