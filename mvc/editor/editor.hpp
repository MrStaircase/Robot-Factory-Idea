#pragma once

#include "draw-sim-contract/idraw.hpp"
#include "draw/sdl_draw.hpp"
#include "simulation/registry.hpp"
#include "draw-sim-contract/event.hpp"

class ImguiDraw: public IDraw{
private:

    SdlDraw& _sdl_draw;
    
public:

    ImguiDraw(SdlDraw&);
    ~ImguiDraw();

    ImguiDraw(const ImguiDraw&) = delete;
    ImguiDraw& operator=(const ImguiDraw&) = delete;
    
    void draw(const Registry&) override;
    const std::vector<Event> get_events() override;
};
