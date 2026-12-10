#include "wait_command.hpp"

WaitCommand::WaitCommand(const unsigned long& _duation_ms):
    duration_ms(_duation_ms) {}

void WaitCommand::start(entt::registry&, entt::entity){
    timer.initialize(Timer::get_current());
}

CommandResult WaitCommand::check(const entt::registry&, entt::entity){
    if (timer.check_trigger(Timer::get_current(), duration_ms)){
        return CommandResult::DONE;
    }
    return CommandResult::INPROGRESS;
}
