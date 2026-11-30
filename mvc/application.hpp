#pragma once

#include "simulation/simulation.hpp"
#include "data-sim-contract/idata.hpp"
#include "draw-sim-contract/idraw.hpp"


class Application{
private:
    IData& _data;
    IDraw& _draw;
    Simulation& _simulation;

public:
    Application(IData&, IDraw&, Simulation&);
    void run();
};