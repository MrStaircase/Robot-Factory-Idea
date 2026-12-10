#include "goto_command.hpp"

GoToCommand::GoToCommand(Vector2I _goal): goal(_goal) {}
GoToCommand::GoToCommand(int x, int y): goal(x, y) {}

void GoToCommand::start(entt::registry& registry, entt::entity entity){
    registry.emplace_or_replace<FindPath>(entity, goal);
}

CommandResult GoToCommand::check(
    const entt::registry& registry,
    entt::entity entity
){
    if (!registry.any_of<FindPath, FollowPath>(entity)){
        return CommandResult::DONE;
    }
    return CommandResult::INPROGRESS;
}