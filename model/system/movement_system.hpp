#pragma once

#include "system/system.hpp"
#include "system/pathfinder_system.hpp"

class MovementSystem : public System{
public:
    void init(entt::registry&) override ;
    void iterate(entt::registry&) override ;
    void event(entt::registry&, const Event&) override ;
    void quit(entt::registry&) override ;
};