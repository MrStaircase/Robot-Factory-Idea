#include "system/pathfinder_system.hpp"

std::vector<Vector2I> PathfinderSystem::find_path(const Transform& t, FindPath& f){
    return _path_finder.a_star_cardinal(t.position, f.goal);
}

void PathfinderSystem::init(Registry& registry){
    if (registry.get_registry().ctx().contains<Grid2>()){
        _path_finder._grid = registry.get_registry().ctx().get<Grid2>();
    }
}

void PathfinderSystem::iterate(Registry& registry){
    for(const entt::entity& entity : registry.view<Transform, FindPath>()){
        const Transform& t = registry.get<Transform>(entity);
        FindPath& f = registry.get<FindPath>(entity);
        FollowPath path{find_path(t, f)};
        registry.remove<FindPath>(entity);
        registry.set<FollowPath>(entity, path);
    }
}


void PathfinderSystem::event(Registry&, const Event&){}
void PathfinderSystem::quit(Registry&){}