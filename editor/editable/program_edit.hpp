#pragma once

#include "imgui.h"

#include "class_edit.hpp"
#include "core/program.hpp"

#include "core/wait_command.hpp"
#include "core/goto_command.hpp"

#include "edit_dispatcher.hpp"
#include "component_edit.hpp"

#include <map>
#include <typeindex>

class ICommandEdit{
public:
    virtual ~ICommandEdit() = default;
    virtual void draw(Command&) = 0;
};

template<typename CommandType>
class CommandEdit: public ICommandEdit{
public:
    void draw(Command& command) final
    {
        draw_typed(static_cast<CommandType&>(command));
    }

    virtual void draw_typed(CommandType&) = 0;
};

class WaitCommandEdit: public ClassEdit<WaitCommand, Command>{
public:
    void draw_typed(WaitCommand& command, EditContext&) override{
        std::string text = "Wait " + std::to_string(command.duration_ms) + " ms";
        ImGui::TextUnformatted(text.c_str());  
    }
};

class GoToCommandEdit: public ClassEdit<GoToCommand, Command>{
public:
    void draw_typed(GoToCommand& command, EditContext&) override{
        const Vector2I& goal = command.goal;
        std::string text = "Go to (" + std::to_string(goal.x) + ", " + std::to_string(goal.y) + ")";
        ImGui::TextUnformatted(text.c_str());
    }
};

class ProgramEdit: public ComponentEdit<Program>{
public:
    ProgramEdit(): ComponentEdit<Program>("Program", false){
        _commands.add<GoToCommand, GoToCommandEdit>();
        _commands.add<WaitCommand, WaitCommandEdit>();
    }

protected:
    void draw_typed(Program& program, EditContext& context) override{
        entt::entity entity = context.entity;

        for (std::size_t i = 0; i < program.commands.size(); ++i)
        {


            ImGui::TextUnformatted(i == program.current_command ? ">" : " ");
            
            ImGui::SameLine();

            ImGui::PushID(static_cast<int>(i));
            if (!_commands.draw(*program.commands[i], context))
            {
                ImGui::TextUnformatted("Unknown command");
            }
            
            ImGui::SameLine();

            ImGui::BeginDisabled(i == program.current_command);

            if (ImGui::SmallButton("Remove")){
                program.remove_command(i);
            }

            ImGui::EndDisabled();

            ImGui::PopID();
        }
        draw_add_command(program, entity);
    }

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

    EditDispatcher<Command> _commands;
};