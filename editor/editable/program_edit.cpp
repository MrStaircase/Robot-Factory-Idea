#include "program_edit.hpp"

void ProgramEdit::draw_commands(Program& program)
{
    int remove_index = -1;

    for (std::size_t i = 0; i < program.commands.size(); ++i)
    {
        ImGui::PushID(static_cast<int>(i));

        bool is_current = (i == program.current_command);
        bool is_running = (is_current && program.running);

        ImGui::TextUnformatted(is_current ? ">" : " ");
        ImGui::SameLine();
        
        std::unordered_map<std::type_index, std::unique_ptr<ICommandEdit>>::iterator found =
            editables.find(std::type_index(typeid(*program.commands[i])));

        if (found != editables.end())
        {
            found->second->draw(*program.commands[i]);
        }

        ImGui::SameLine();

        ImGui::BeginDisabled(is_running);
        if (ImGui::SmallButton("Remove"))
        {
            remove_index = static_cast<int>(i);
        }
        ImGui::EndDisabled();

        ImGui::PopID();
    }

    if (remove_index >= 0)
    {
        std::size_t index = static_cast<std::size_t>(remove_index);
        program.commands.erase(program.commands.begin() + remove_index);

        if (index < program.current_command)
        {
            --program.current_command;
        }
    }
}

void ProgramEdit::draw_add_command(Program& program, entt::entity entity)
{
    Goal& goal = goals[entity];

    ImGui::Separator();
    ImGui::SliderInt("x", &goal.x, 0, max_x);
    ImGui::SliderInt("y", &goal.y, 0, max_y);

    if (ImGui::Button("Add find path command"))
    {
        program.commands.push_back(std::make_unique<GoToCommand>(goal.x, goal.y));
    }

    unsigned long& wait = waits[entity];

    ImGui::Separator();

    ImGui::InputScalar("miliseconds", ImGuiDataType_U64, &wait);

    if (ImGui::Button("Add wait command"))
    {
        program.commands.push_back(std::make_unique<WaitCommand>(wait));
    }

}

void ProgramEdit::draw(entt::registry& registry, entt::entity entity){

    if (!registry.all_of<Program>(entity)) return;

    Program& program = registry.get<Program>(entity);

    ImGui::PushID(static_cast<int>(entt::to_integral(entity)));

    std::string text = "Program " + std::to_string(entt::to_integral(entity));

    if (ImGui::CollapsingHeader(text.c_str(), ImGuiTreeNodeFlags_DefaultOpen))
    {
        draw_commands(program);
        draw_add_command(program, entity);
    }

    ImGui::PopID();
}