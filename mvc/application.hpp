#pragma once

#include "simulation/simulation.hpp"
#include "data-sim-contract/idata.hpp"
#include "draw-sim-contract/idraw.hpp"
#include "timer.hpp"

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