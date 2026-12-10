#pragma once

#include <entt/entt.hpp>

#include "core/grid.hpp"

#include "system/pathfinder_system.hpp"
#include "system/program_system.hpp"

void fill_example_registry(entt::registry& registry){
    registry.ctx().emplace<Grid2>(Vector2F{50, 50}, Vector2F{100, 100});

    entt::entity e = registry.create();
    registry.emplace_or_replace<Transform>(e, Vector2I{0, 0});
    registry.emplace_or_replace<Program>(e);
    registry.emplace_or_replace<StartProgram>(e);

    // e = registry.create();
    // registry.emplace_or_replace<Transform>(e, Vector2I{7, 5});
    // registry.emplace_or_replace<Program>(e);
    // registry.emplace_or_replace<StartProgram>(e);
}