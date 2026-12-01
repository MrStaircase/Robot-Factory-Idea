#pragma once

#include <SDL3/SDL.h>
#include "draw-sim-contract/idraw.hpp"
#include "simulation/registry.hpp"


class SdlDrawManager{};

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
    
    void render_scene(const Registry&);
    void present();

    void draw(const Registry&) override;
    const std::vector<Event> get_events() override;
    const std::vector<SDL_Event> get_raw_events();
};