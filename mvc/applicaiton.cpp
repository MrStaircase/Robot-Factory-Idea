#include "application.hpp"

Application::Application(IData& data, IDraw& draw, Simulation& simulation):
    _data(data), _draw(draw), _simulation(simulation) {}

void Application::run() {
    SimulationState state = _simulation.init();
    while (state == SimulationState::CONTINUE){
        for (const Event& event : _draw.get_events()){
            if (event.type == EventType::QUIT){
                _simulation.quit();
                return;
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
    }
    _simulation.quit();
}