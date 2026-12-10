#pragma once

#include <entt/entt.hpp>

enum class CommandResult{
    DONE,
    INPROGRESS,
    FAILURE
};

class Command{
public: 
    virtual ~Command() = default;

    virtual void start(entt::registry&, entt::entity) {}

    virtual CommandResult check(const entt::registry&, entt::entity){
        return CommandResult::DONE;
    }
    
    virtual void clean(entt::registry&, entt::entity) {}
};

