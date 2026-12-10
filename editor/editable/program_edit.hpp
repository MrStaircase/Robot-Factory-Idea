#pragma once

#include "imgui.h"

#include "ieditable.hpp"
#include "core/find_path.hpp"
#include "core/follow_path.hpp"
#include "core/program.hpp"
#include "core/timer.hpp"

#include <map>

class ProgramEdit: public IEditable{
private:
    struct Goal
    {
        int x = 0;
        int y = 0;
    };

    std::unordered_map<entt::entity, Goal> goals;
    int max_x = 7;
    int max_y = 5;
    
    std::unordered_map<entt::entity, unsigned long> waits;

    void draw_commands(Program& program);
    void draw_add_command(Program& program, entt::entity entity);

public:
    void draw(entt::registry&, entt::entity) override;
};