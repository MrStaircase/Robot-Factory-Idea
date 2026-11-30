#pragma once

#include "simulation/simulation.hpp"

class Application{
private:
    IData& _data;
    IDraw& _draw;
    Simulation& _simulation;

public:
    Application(IData&, IDraw&, Simulation&);
    void run();
};