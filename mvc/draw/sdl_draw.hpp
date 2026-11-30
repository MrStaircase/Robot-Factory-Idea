#pragma once

#include "../draw-sim-contract/idraw.hpp"

class SdlDrawManager{};

class SdlDraw: public IDraw{
private:
    SdlDrawManager& _manager;
public:
    SdlDraw(SdlDrawManager& manager): _manager(manager) {}
    void draw(const Registry&) override {}
    std::vector<Event> get_events() override { return {}; }
};