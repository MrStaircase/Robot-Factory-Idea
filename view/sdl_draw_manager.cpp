#include "sdl_draw_manager.hpp"

#include "core/grid.hpp"
#include "system/pathfinder_system.hpp"

namespace{

void render_grid(SDL_Renderer* renderer, SDL_Window*, const entt::registry& registry){
    const Grid2& grid = registry.ctx().get<Grid2>();

    SDL_SetRenderDrawColor(renderer, 200, 200, 200, 50);

    for (std::size_t i = 0; i < 30; i++){
        float starting = grid.origin[1] + 0.5 * grid.basis[1];
        float offset = grid.basis[1];
        SDL_RenderLine(renderer, -100, starting + i * offset, 2000, starting + i * offset);

        SDL_RenderLine(renderer, starting + i * offset, -100, starting + i * offset, 2000);
    }
}

void render_vector2f(SDL_Renderer* renderer, SDL_Window*, const entt::registry& registry){
    SDL_SetRenderDrawColor(renderer, 200, 20, 20, 255);

    for (entt::entity entity : registry.view<Vector2F>()){
        const Vector2F& vec = registry.get<Vector2F>(entity);
        SDL_RenderLine(renderer, 0, 0, vec.x, vec.y);
    }
}

void render_transform(SDL_Renderer* renderer, SDL_Window*, const entt::registry& registry){
    const Grid2& grid = registry.ctx().get<Grid2>();

    SDL_SetRenderDrawColor(renderer, 20, 200, 20, 255);
    for (entt::entity e : registry.view<Transform>()){
        const Transform& t = registry.get<Transform>(e);
        Vector2F position = grid.origin + t.position.element_wise_product(grid.basis);

        const SDL_FRect rect = SDL_FRect(position.x - 25, position.y - 25, 50, 50);

        SDL_RenderFillRect(renderer, &rect);
    }
}

}

SdlDrawManager::SdlDrawManager(){
    renderers.push_back(&render_grid);
    renderers.push_back(&render_vector2f);
    renderers.push_back(&render_transform);
}

void SdlDrawManager::render(SDL_Renderer* renderer, SDL_Window* window, const entt::registry& registry){
    for (render_action action: renderers){
        action(renderer, window, registry);
    }
}

