#pragma once

#include "../simulation/simulation.hpp"

enum class DataRequest{NONE, LOAD, SAVE};

class IData{
    public:
    virtual ~IData() = default;
    virtual bool load(Registry&) = 0;
    virtual void save(const Registry&) = 0;
};