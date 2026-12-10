#pragma once

#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlrenderer3.h"

#include "draw-contract/idraw.hpp"
#include "event.hpp"
#include "sdl_draw.hpp"
#include <entt/entt.hpp>

#include "editable/class_edit.hpp"
#include "editable/component_edit.hpp"
#include <memory>

class ImguiDraw: public IDraw{
private:

    SdlDraw& _sdl_draw;

    std::vector<std::unique_ptr<IComponentEdit>> _editables;
    void register_editables();
    
public:

    ImguiDraw(SdlDraw&);
    ~ImguiDraw();

    ImguiDraw(const ImguiDraw&) = delete;
    ImguiDraw& operator=(const ImguiDraw&) = delete;
    
    void draw(entt::registry&) override;
    const std::vector<Event> get_events() override;
};
