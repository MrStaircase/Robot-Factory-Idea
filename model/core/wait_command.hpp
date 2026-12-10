#pragma once

#include "command.hpp"
#include "timer.hpp"

class WaitCommand: public Command{
public:
    Timer timer;
    unsigned long duration_ms;

    WaitCommand(const unsigned long&);

    void start(entt::registry&, entt::entity) override ;
    CommandResult check(const entt::registry&, entt::entity) override ;
};
