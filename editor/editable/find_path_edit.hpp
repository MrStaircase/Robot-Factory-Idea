#pragma once

#include "imgui.h"

#include "ieditable.hpp"
#include "core/find_path.hpp"
#include "core/follow_path.hpp"
#include "core/transform.hpp"

#include <map>

class FindPathEdit: public IEditable{
private:
    struct Goal
    {
        int x = 0;
        int y = 0;
    };

    std::unordered_map<entt::entity, Goal> targets;
    int max_x = 7;
    int max_y = 5;
public:
    void draw(entt::registry&, entt::entity) override;
};