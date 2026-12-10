#pragma once

#include <entt/entt.hpp>
#include <vector>
#include <functional>

enum class CommandResult{
    DONE,
    INPROGRESS,
    FAILURE
};

struct Command{
    std::function<void(entt::registry&, entt::entity)> start;
    std::function<CommandResult(const entt::registry&, entt::entity)> check;
    std::function<void(entt::registry&, entt::entity)> clean;

    static void do_nothing(entt::registry&, entt::entity) {}
    static CommandResult no_check(const entt::registry&, entt::entity) {
        return CommandResult::DONE;
    }
};

class Program{
public:
    std::vector<Command> commands;
    std::size_t current_command = 0;
    bool started = false;

    Program& operator++(){
        ++current_command;
        
        if (current_command == commands.size()){
            current_command = 0;
        }

        return *this;
    }

    Program& operator++(int){
        current_command++;
        
        if (current_command == commands.size()){
            current_command = 0;
        }

        return *this;
    }
};