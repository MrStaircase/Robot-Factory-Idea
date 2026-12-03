#include "movement_system.hpp"

void MovementSystem::init(entt::registry&){
    
}

void MovementSystem::iterate(entt::registry& registry){
    for (entt::entity e : registry.view<Transform, FollowPath>()){
        Transform& t = registry.get<Transform>(e);
        FollowPath& f = registry.get<FollowPath>(e);
        
        t.position = f.path.back();
        f.path.pop_back();

        if (f.path.empty()){
            registry.remove<FollowPath>(e);
        }
    }
}

void MovementSystem::event(entt::registry&, const Event&){

}

void MovementSystem::quit(entt::registry&){

}