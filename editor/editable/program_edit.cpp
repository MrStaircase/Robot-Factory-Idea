#include "program_edit.hpp"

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