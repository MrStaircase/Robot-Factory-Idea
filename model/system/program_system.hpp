#pragma once

#include "core/program.hpp"
#include "system/system.hpp"
#include <entt/entt.hpp>

class ProgramSystem : public System{
public:
    static constexpr std::size_t MAX_COMMANDS_PER_TICK = 10;

    void init(entt::registry& registry) override { }

    void iterate(entt::registry& registry) override {
        auto view = registry.view<Program>();

        for (entt::entity entity : view){
            Program& program = registry.get<Program>(entity);

            if (program.commands.empty()){
                program.started = false;
                continue;
            } else if (!program.started){
                program.commands[program.current_command].start(registry, entity);
                program.started = true;
            }

            std::size_t commands_started = 0;

            while (commands_started < MAX_COMMANDS_PER_TICK &&
                program.commands[program.current_command].check(registry, entity) == CommandResult::DONE
            ){
                program.commands[program.current_command].clean(registry, entity);
                ++program;
                program.commands[program.current_command].start(registry, entity);
                ++commands_started;
            }
        }
    }

    void event(entt::registry& registry, const Event& event) override {

    }
};