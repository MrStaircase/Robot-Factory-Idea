#pragma once

#include <entt/entt.hpp>

class Registry{
private:
    entt::registry registry;
public:
    void init(){
        // registry.ctx().emplace<GameState>();
        
        // entt::entity e = registry.create();
        // registry.emplace<DrawRect>(e, Rect{0, 0, 50, 50}, Color{0, 0, 0});
        // registry.emplace<AroundAPoint>(e, Point{500, 300}, 100.f, 0.f);
        // registry.emplace<Selectable>(e);

        // e = registry.create();
        // registry.emplace<DrawRect>(e, Rect{0, 0, 150, 50}, Color{0, 0, 255});
        // registry.emplace<AroundAPoint>(e, Point{200, 500}, 100.f, 1.5f);
        // registry.emplace<Selectable>(e);
    }

    void destroy(const entt::entity& entity){
        registry.destroy(entity);
    }

    bool valid(const entt::entity& entity) const{
        return registry.valid(entity);
    }

    entt::entity create_new_entity(){
        return registry.create();
    }
    
    entt::entity create(){
        return registry.create();
    }

    template<typename Component>
    Component& get(const entt::entity& entity){
        return registry.get<Component>(entity);
    }
    template<typename Component>
    const Component& get(const entt::entity& entity) const{
        return registry.get<Component>(entity);
    }

    template<typename Component>
    Component* try_get(const entt::entity& entity){
        return registry.try_get<Component>(entity);
    }
    template<typename Component>
    const Component* try_get(const entt::entity& entity) const{
        return registry.try_get<Component>(entity);
    }

    template<typename Component>
    void set(const entt::entity& entity, const Component& value){
        registry.emplace_or_replace<Component>(entity, value);
    }
    template<typename Component>
    void set(const entt::entity& entity, Component&& value){
        registry.emplace_or_replace<Component>(entity, std::move(value));
    }

    template<typename Component>
    void emplace_or_replace(const entt::entity& entity, const Component& value){
        registry.emplace_or_replace<Component>(entity, value);
    }
    template<typename Component>
    void emplace_or_replace(const entt::entity& entity, Component&& value){
        registry.emplace_or_replace<Component>(entity, std::move(value));
    }

    template<typename... Components>
    bool has_all(const entt::entity& entity) const{
        return registry.all_of<Components...>(entity);
    }
    template<typename... Components>
    bool all_of(const entt::entity& entity) const{
        return registry.all_of<Components...>(entity);
    }

    template<typename... Components>
    auto view(){
        return registry.view<Components...>();
    }

    template<typename Component>
    void remove(const entt::entity& entity){
        if (!registry.all_of<Component>(entity)) {
            return;
        }

        registry.remove<Component>(entity);
    }

    entt::registry& get_registry() {
        return registry;
    }

    const entt::registry& get_registry() const {
        return registry;
    }
};
