#pragma once

#include "../data-sim-contract/idata.hpp"
#include "json_manager.hpp"

class JsonData: public IData{
private:
    JsonManager& _manager;
public:
    JsonData(JsonManager& manager): _manager(manager) {}
    bool load(Registry&) override { return false; }
    void save(const Registry&) override {}
};