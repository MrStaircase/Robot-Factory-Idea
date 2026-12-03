#include "application.hpp"
#include "example_registry.hpp"

namespace{
    constexpr int MILLISECOND_IN_SECOND = 1000;
    constexpr int FRAME_RATE_PER_SECOND = 5;
    constexpr int FRAME_TIME = MILLISECOND_IN_SECOND / FRAME_RATE_PER_SECOND;
}

Application::Application(IData& data, IDraw& draw, Simulation& simulation):
    _data(data), _draw(draw), _simulation(simulation) {
        _tick_rate.initialize(Timer::get_current());
    }

SimulationState Application::iterate(){
    SimulationState state;
    for (const Event& event : _draw.get_events()){
        if (event.type == EventType::QUIT){
            _simulation.quit();
            return SimulationState::QUIT;
        }
        // FAILURE checkup in the loop are ommited for simplicity
        state = _simulation.event(event);
    }
    state = _simulation.iterate();

    if (_simulation.data_request == DataRequest::LOAD){
        _data.load(_simulation.registry, "temp_save.json");
    }

    if (_simulation.data_request == DataRequest::SAVE){
        _data.save(_simulation.registry, "temp_save.json");
    }

    _draw.draw(_simulation.registry);

    return state;
}

void Application::run() {
    SimulationState state = _simulation.init();
    fill_example_registry(_simulation.registry);
    while (state == SimulationState::CONTINUE){
        while(_tick_rate.check_trigger(Timer::get_current(), FRAME_TIME)){
            state = iterate();
            if (state != SimulationState::CONTINUE) {
                break;
            }
        }
    }
    _simulation.quit();
}