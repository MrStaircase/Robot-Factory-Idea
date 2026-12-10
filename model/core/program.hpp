#pragma once

#include <entt/entt.hpp>
#include <vector>
#include <functional>
#include "command.hpp"

class Program{
public:
    Program() = default;

    Program(const Program&) = delete;
    Program& operator=(const Program&) = delete;

    Program(Program&&) noexcept = default;
    Program& operator=(Program&&) noexcept = default;

    std::vector<std::unique_ptr<Command>> commands;
    std::size_t current_command = 0;
    bool running = false;
    bool cyclic = true;

    Program& operator++() {
        if (commands.empty()) return *this;

        ++current_command;
        
        if (current_command >= commands.size()){
            current_command = 0;
            running = cyclic;
        }

        return *this;
    }

    Program& operator++(int) {
        if (commands.empty()) return *this;

        current_command++;
        
        if (current_command >= commands.size()){
            current_command = 0;
            running = cyclic;
        }

        return *this;
    }

    void add_command(std::unique_ptr<Command> command) {
        commands.push_back(std::move(command));
    }

    void remove_command(const std::size_t& index) {
        if (index > commands.size()){
            throw std::out_of_range("Program::remove_command: index out of range");
        }
        
        if (running && index == current_command){
            throw std::logic_error("Program::remove_command: cannot remove current command");
        }

        commands.erase(commands.begin() + index);

        if (index < current_command){
            current_command--;
        }
    }
};