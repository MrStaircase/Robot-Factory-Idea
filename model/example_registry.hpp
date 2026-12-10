#pragma once

#include <entt/entt.hpp>

#include "core/grid.hpp"

#include "system/pathfinder_system.hpp"
#include "system/program_system.hpp"

void fill_example_registry(entt::registry& registry){
    registry.ctx().emplace<Grid2>(Vector2F{50, 50}, Vector2F{100, 100});
    
    entt::entity e = registry.create();
    registry.emplace_or_replace<Vector2F>(e, 500.0f, 300.0f);

    e = registry.create();
    registry.emplace_or_replace<Vector2F>(e, 200.0f, 200.0f);
    
    e = registry.create();
    registry.emplace_or_replace<Vector2F>(e, 900.0f, 50.0f);

    e = registry.create();
    registry.emplace_or_replace<Transform>(e, Vector2I{1, 1});
    registry.emplace_or_replace<FindPath>(e, Vector2I{5, 5});
    registry.emplace_or_replace<Program>(e);
}