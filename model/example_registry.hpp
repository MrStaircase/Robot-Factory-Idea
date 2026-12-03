#include <entt/entt.hpp>

#include "core/grid.hpp"

void fill_example_registry(entt::registry& registry){
    registry.ctx().emplace<Grid2>(Vector2F{0, 0}, Vector2F{50, 50});
}