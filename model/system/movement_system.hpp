#pragma once

#include "system.hpp"

#include "core/transform.hpp"
#include "core/follow_path.hpp"

class MovementSystem : public System{
public:
    void init(entt::registry&) override ;
    void iterate(entt::registry&) override ;
    void event(entt::registry&, const Event&) override ;
};