#pragma once

#include "simulation.hpp"
#include "data-contract/idata.hpp"
#include "draw-contract/idraw.hpp"
#include "core/timer.hpp"

class Application{
private:
    IData& _data;
    IDraw& _draw;
    Simulation& _simulation;
    Timer _tick_rate;

public:
    Application(IData&, IDraw&, Simulation&);
    SimulationState iterate();
    void run();
};