#pragma once

#include <functional>
#include "nlohmann/json.hpp"
#include <entt/entt.hpp>

namespace{
    template<typename T>
    concept JsonConvertible = requires(
        const T& const_component,
        T& mutable_component,
        nlohmann::json& mutable_json,
        const nlohmann::json& const_json
    ) {
        { to_json(mutable_json, const_component) } -> std::same_as<void>;
        { from_json(const_json, mutable_component) } -> std::same_as<void>;
    };
}

class JsonManager {
private:
    using Serializer = void(*)(
        const entt::registry&,
        entt::entity,
        nlohmann::json&
    );

    using Deserializer = void(*)(
        entt::registry&,
        entt::entity,
        const nlohmann::json&
    );

    using HasComponent = bool(*)(
        const entt::registry&,
        entt::entity
    );

    struct ComponentFactory {
        Serializer serialize;
        Deserializer deserialize;
        HasComponent has;
    };

    using FactoryMap = std::unordered_map<std::string, ComponentFactory>;
    using FactoryCIterator = FactoryMap::const_iterator;

    template<typename T>
    static void serialize_component(
        const entt::registry& registry,
        entt::entity entity,
        nlohmann::json& json
    ){
        if constexpr (std::is_empty_v<T>) {
            json = nlohmann::json::object();
        } else {
            json = registry.get<T>(entity);
        }
    }

    template <typename T>
    static void deserialize_component(
        entt::registry& registry,
        entt::entity entity,
        const nlohmann::json& json
    ) {
        if constexpr (std::is_empty_v<T>) {
            registry.emplace_or_replace<T>(entity);
        } else {
            registry.emplace_or_replace<T>(entity, json.get<T>());
        }
    }

    template <typename T>
    static bool has_component(const entt::registry& registry, entt::entity entity) {
        return registry.all_of<T>(entity);
    }
    
    FactoryMap _factories;

public:

    JsonManager();

    template <JsonConvertible T>
    bool register_component(const std::string& json_key) {
        ComponentFactory factory;

        factory.serialize = &serialize_component<T>;
        factory.deserialize = &deserialize_component<T>;
        factory.has = &has_component<T>;

        _factories.emplace(json_key, factory);

        return true;
    }

    void serialize_entity(
        const entt::registry&,
        entt::entity,
        nlohmann::json&
    ) const;

    void deserialize_entity(
        entt::registry&,
        entt::entity,
        const nlohmann::json&
    ) const;

    bool is_registered(const std::string&) const;

    std::size_t registered_count() const;
};