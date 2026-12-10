#include "program_edit.hpp"

struct FindPathStart
{
    Vector2I target;

    void operator()(entt::registry& registry, entt::entity entity) const
    {
        registry.emplace<FindPath>(entity, target);
    }
};

inline CommandResult find_path_check(const entt::registry& registry, entt::entity entity)
{
    if (!registry.any_of<FindPath, FollowPath>(entity))
    {
        return CommandResult::DONE;
    }
    return CommandResult::INPROGRESS;
}

inline void do_nothing(entt::registry& registry, entt::entity entity){}

inline Command make_find_path_command(int x, int y)
{
    Command command;
    command.start = FindPathStart{Vector2I{x, y}};
    command.check = find_path_check;
    command.clean = do_nothing;
    return command;
}

struct WaitStart
{
    std::shared_ptr<Timer> timer;
    
    void operator()(entt::registry& registry, entt::entity entity) const
    {
        timer->initialize(Timer::get_current());
    }
};

struct WaitCheck{
    std::shared_ptr<Timer> timer;
    unsigned long miliseconds;
    
    CommandResult operator()(const entt::registry& registry, entt::entity entity) const
    {
        if (timer->check_trigger(Timer::get_current(), miliseconds)){
            return CommandResult::DONE;
        }
        return CommandResult::INPROGRESS;
    }
};

inline Command make_wait_command(unsigned long miliseconds){
    std::shared_ptr<Timer> timer = std::make_shared<Timer>();

    Command command;
    command.start = WaitStart{timer};
    command.check = WaitCheck{timer, miliseconds};
    command.clean = do_nothing;
    return command;
}

void ProgramEdit::draw_commands(Program& program)
{
    int remove_index = -1;

    for (std::size_t i = 0; i < program.commands.size(); ++i)
    {
        ImGui::PushID(static_cast<int>(i));

        bool is_current = (i == program.current_command);
        bool is_running = (is_current && program.started);

        ImGui::TextUnformatted(is_current ? ">" : " ");
        ImGui::SameLine();
        // ImGui::TextUnformatted(program.commands[i].label.c_str());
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
        program.commands.push_back(make_find_path_command(goal.x, goal.y));
    }

    unsigned long& wait = waits[entity];

    ImGui::Separator();

    ImGui::InputScalar("miliseconds", ImGuiDataType_U64, &wait);

    if (ImGui::Button("Add wait command"))
    {
        program.commands.push_back(make_wait_command(wait));
    }

}

void ProgramEdit::draw(entt::registry& registry, entt::entity entity){

    if (!registry.all_of<Program>(entity)) return;

    Program& program = registry.get<Program>(entity);

    ImGui::PushID(static_cast<int>(entt::to_integral(entity)));

    if (ImGui::CollapsingHeader("Program", ImGuiTreeNodeFlags_DefaultOpen))
    {
        draw_commands(program);
        draw_add_command(program, entity);
    }

    ImGui::PopID();
}