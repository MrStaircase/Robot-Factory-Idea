#pragma once

#include "simulation/simulation.hpp"

class JsonManager{};
class SdlDrawManager{};

class JsonData: public IData{
private:
    JsonManager& _manager;
public:
    JsonData(JsonManager& manager): _manager(manager) {}
    bool load(Registry&) override { return false; }
    void save(const Registry&) override {}
};
class SdlDraw: public IDraw{
private:
    SdlDrawManager& _manager;
public:
    SdlDraw(SdlDrawManager& manager): _manager(manager) {}
    void draw(const Registry&) override {}
    std::vector<Event> get_events() override { return {}; }
};

class Application{
private:
    IData& _data;
    IDraw& _draw;
    Simulation& _simulation;

public:
    Application(IData&, IDraw&, Simulation&);
    void run();
};