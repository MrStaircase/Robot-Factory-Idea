#pragma once

#include <SDL3/SDL.h>
#include "draw-contract/idraw.hpp"
#include <entt/entt.hpp>
#include "sdl_draw_manager.hpp"

class SdlDraw: public IDraw{
private:
    SdlDrawManager& _manager;
    SDL_Window* _window = nullptr;
    SDL_Renderer* _renderer = nullptr;
public:
    SdlDraw(SdlDrawManager&);
    ~SdlDraw();

    SdlDraw(const SdlDraw&) = delete;
    SdlDraw& operator=(const SdlDraw&) = delete;

    SDL_Window* window();
    SDL_Renderer* renderer();
    
    void render_scene(const entt::registry&);
    void present();

    void draw(const entt::registry&) override;
    const std::vector<Event> get_events() override;
    const std::vector<SDL_Event> get_raw_events();
};