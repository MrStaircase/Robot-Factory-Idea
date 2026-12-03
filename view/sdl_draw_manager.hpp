#pragma once

#include <SDL3/SDL.h>

#include <entt/entt.hpp>

class SdlDrawManager{
    using render_action = void(*)(SDL_Renderer*, SDL_Window*, const entt::registry&);
    std::vector<render_action> renderers;

public:
    SdlDrawManager();

    void render(SDL_Renderer*, SDL_Window*, const entt::registry&);
};