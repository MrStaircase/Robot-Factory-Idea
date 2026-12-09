#pragma once

#include "system/system.hpp"
#include <entt/entt.hpp>

#include "core/path_finder.hpp"
#include "core/find_path.hpp"
#include "core/transform.hpp"
#include "core/follow_path.hpp"
#include "core/solid.hpp"

#include <functional>

class PathfinderSystem : public System{
private:
    Pathfinder _path_finder;
public:
    std::vector<Vector2I> find_path(const Transform&, FindPath&);

    void init(entt::registry&) override ;
    void iterate(entt::registry&) override ;
    void event(entt::registry&, const Event&) override ;
};