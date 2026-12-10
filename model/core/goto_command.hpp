#pragma once

#include "command.hpp"
#include "find_path.hpp"
#include "follow_path.hpp"

class GoToCommand: public Command{
public:
    Vector2I goal;

    GoToCommand(Vector2I);
    GoToCommand(int, int);

    void start(entt::registry&, entt::entity) override;
    CommandResult check(const entt::registry&, entt::entity) override;
};
