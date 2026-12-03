#pragma once

#include "registry.hpp"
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

    void init(Registry&) override ;
    void iterate(Registry&) override ;
    void event(Registry&, const Event&) override ;
    void quit(Registry&) override ;
};