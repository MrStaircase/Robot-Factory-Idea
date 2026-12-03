#pragma once

#include <entt/entt.hpp>
#include "core/grid.hpp"
#include "core/path_find.hpp"
#include "system/system.hpp"
#include <functional>

struct Solid{};

struct Transform{
    Vector2I position;
};

struct FindPath{
    Vector2I goal;
};

struct FollowPath{
    std::vector<Vector2I> path;
};

class PathfinderSystem : public System{
private:
    Pathfinder _path_finder;
public:
    std::vector<Vector2I> find_path(const Transform&, FindPath&);

    void init(entt::registry&) override ;
    void iterate(entt::registry&) override ;
    void event(entt::registry&, const Event&) override ;
    void quit(entt::registry&) override ;
};