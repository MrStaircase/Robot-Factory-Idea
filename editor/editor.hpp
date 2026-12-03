#pragma once

#include "draw-contract/idraw.hpp"
#include "draw-contract/event.hpp"
#include "sdl_draw.hpp"
#include <entt/entt.hpp>

class ImguiDraw: public IDraw{
private:

    SdlDraw& _sdl_draw;
    
public:

    ImguiDraw(SdlDraw&);
    ~ImguiDraw();

    ImguiDraw(const ImguiDraw&) = delete;
    ImguiDraw& operator=(const ImguiDraw&) = delete;
    
    void draw(const entt::registry&) override;
    const std::vector<Event> get_events() override;
};
