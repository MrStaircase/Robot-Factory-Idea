#pragma once

#include "../simulation/simulation.hpp"

class JsonManager{};

class JsonData: public IData{
private:
    JsonManager& _manager;
public:
    JsonData(JsonManager& manager): _manager(manager) {}
    bool load(Registry&) override { return false; }
    void save(const Registry&) override {}
};