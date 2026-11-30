#pragma once

#include <functional>
#include "nlohmann/json.hpp"

class JsonManager {;
private:
    using Serializer = void(*)(
        const Registry&,
        entt::entity,
        nlohmann::json&
    );

    using Deserializer = void(*)(
        Registry&,
        entt::entity,
        const nlohmann::json&
    );

    using HasComponent = bool(*)(
        const Registry&,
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
        const Registry&,
        entt::entity,
        nlohmann::json&
    ){
        if constexpr (std::is_empty_v<T>) {
            json = nlohmann::json::object();
        } else {
            json = Registry.get<T>(entity);
        }
    }

    template <typename T>
    static void deserialize_component(
        Registry& registry,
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
    static bool has_component(const Registry& registry, entt::entity entity) {
        return registry.all_of<T>(entity);
    }

    FactoryMap _factories;

public:
    static JsonManager& instance(){
        static JsonManager manager;
        return manager;
    }

    template <typename T>
    bool register_component(const std::string& json_key) {
        ComponentFactory factory;

        factory.serialize = &serialize_component<T>;
        factory.deserialize = &deserialize_component<T>;
        factory.has = &has_component<T>;

        factories.emplace(json_key, factory)

        return true;
    }

    nlohmann::json serialize_entity(
        const Registry& registry,
        const entt::entity& entity
    ) const {
        nlohmann::json result = nlohmann::json::object();

        for (
            FactoryCIterator it = _factories.cbegin();
            it != _factories.cend();
            ++it
        ) {
            const std::string& json_key = it->first;
            const ComponentFactory& factory = it->second;

            if (factory.has(registry, entity)) {
                factory.serialize(registry, entity, result[json_key]);
            }
        }

        return result;
    }

    void deserialize_entity(
        Registry& registry,
        const entt::entity& entity,
        const nlohmann::json& json
    ) const {
        if (!json.is_object()) {
            throw std::runtime_error(
                "deserialize_entity: Entity component data must be a JSON object"
            );
        }

        for (
            nlohmann::json::const_iterator it = json.begin();
            it != json.end();
            ++it
        ){
            if (!_factories.contains(it.key())) {
                throw std::runtime_error("Unknown component type: " + it.key());
            }
        }

        for (
            nlohmann::json::const_iterator it = json.begin();
            it != json.end();
            ++it
        ){
            const ComponentFactory& factory = _factories.at(it.key());
            try {
                factory.deserialize(registry, entity, it.value());
            } catch (const nlohmann::json::exception& error) {
                throw std::runtime_error(
                    "Component '" + it.key() + "': " + error.what()
                );
            }
        }
    }

    bool is_registered(const std::string& json_key) const {
        return _factories.contains(json_key);
    }

    std::size_t registered_count() const {
        return _factories.size();
    }
};