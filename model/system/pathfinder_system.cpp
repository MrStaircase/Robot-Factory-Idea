#include "system/pathfinder_system.hpp"
#include "core/follow_path.hpp"
#include "core/solid.hpp"

std::vector<Vector2I> PathfinderSystem::find_path(const Transform& t, FindPath& f){
    return _path_finder.a_star_cardinal(t.position, f.goal);
}

void PathfinderSystem::init(entt::registry& registry){
    if (registry.ctx().contains<Grid2>()){
        _path_finder._grid = registry.ctx().get<Grid2>();
    }
}

void PathfinderSystem::iterate(entt::registry& registry){
    for(const entt::entity& entity : registry.view<Transform, FindPath>()){
        const Transform& t = registry.get<Transform>(entity);
        FindPath& f = registry.get<FindPath>(entity);
        FollowPath path{find_path(t, f)};
        registry.remove<FindPath>(entity);
        registry.emplace_or_replace<FollowPath>(entity, path);
    }
}


void PathfinderSystem::event(entt::registry&, const Event&){}