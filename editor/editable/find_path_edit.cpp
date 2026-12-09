#include "find_path_edit.hpp"

void FindPathEdit::draw(entt::registry& registry, entt::entity entity){
    if (registry.all_of<FollowPath>(entity))
    {
        return;
    }

    if (!registry.all_of<Transform>(entity))
    {
        return;
    }

    ImGui::PushID(static_cast<int>(entt::to_integral(entity)));
    
    Goal& goal = targets[entity];
    
    ImGui::Text("entity: %d", entity);

    ImGui::SliderInt("x", &goal.x, 0, max_x);
    ImGui::SliderInt("y", &goal.y, 0, max_y);

    if (ImGui::Button("Find path"))
    {
        registry.emplace<FindPath>(entity, Vector2I{goal.x, goal.y});
        targets.erase(entity);
    }

    ImGui::PopID();
}