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

class WorldSystem : public System{
private:
public:
    void find_path(const entt::entity&, const Transform&, FindPath&);
    using find_path_function = std::function<void(const entt::entity&, const Transform&, FindPath&)>;
    
    Registry& registry;
    Grid2 grid;

    WorldSystem() = delete;

    WorldSystem(Registry&);
    WorldSystem(Registry&, const Grid2&);
    WorldSystem(Registry&, Grid2&&);

    void init(Registry&) override ;
    void iterate(Registry&) override ;
    void event(Registry&, const Event&) override ;
    void quit(Registry&) override ;
};