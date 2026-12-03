#include "sdl_draw.hpp"

SdlDraw::SdlDraw(SdlDrawManager& manager): _manager(manager) {
    if (!SDL_Init(SDL_INIT_VIDEO)){
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return;
    }

    if (!SDL_CreateWindowAndRenderer(
        "SDL3 Standard Main", 800, 600, 0, &_window, &_renderer)
    ) {
        SDL_Log("SDL_CreateWindowAndRenderer failed: %s", SDL_GetError());
        SDL_Quit();
    }
}

SdlDraw::~SdlDraw(){
    SDL_DestroyRenderer(_renderer);
    SDL_DestroyWindow(_window);
    SDL_Quit();
}

SDL_Window* SdlDraw::window(){
    return _window;
}

SDL_Renderer* SdlDraw::renderer(){
    return _renderer;
}

void SdlDraw::render_scene(const entt::registry& registry){
    SDL_SetRenderDrawColor(_renderer, 30, 35, 45, 255);
    SDL_RenderClear(_renderer);
    
    // Draw a red rectangle
    SDL_FRect rect = { 300.0f, 200.0f, 200.0f, 150.0f };
    SDL_SetRenderDrawColor(_renderer, 220, 60, 60, 255);
    SDL_RenderFillRect(_renderer, &rect);
}

void SdlDraw::present(){
    SDL_RenderPresent(_renderer);
}

void SdlDraw::draw(const entt::registry& registry){
    render_scene(registry);
    present();
}

const std::vector<Event> SdlDraw::get_events(){
    std::vector<Event> events;
    SDL_Event event;
    
    while(SDL_PollEvent(&event)){
        if (event.type == SDL_EVENT_QUIT) {
            events.emplace_back(EventType::QUIT);
        }
        else{
            events.emplace_back();
        }
    }

    return events;
}

const std::vector<SDL_Event> SdlDraw::get_raw_events(){
    std::vector<SDL_Event> events;
    SDL_Event event;
     
    while(SDL_PollEvent(&event)){
        events.push_back(event);
    }

    return events;
}