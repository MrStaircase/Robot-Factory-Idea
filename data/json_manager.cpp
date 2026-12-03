#include "json_manager.hpp"

// #include "simulation/core/vector.hpp"

// NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Vector2F, x, y);

JsonManager::JsonManager(){
    // register_component<Vector2F>("Vector2F");
}

void JsonManager::serialize_entity(
    const entt::registry& registry,
    entt::entity entity,
    nlohmann::json& json
) const {
    json = nlohmann::json::object();

    for (
        FactoryCIterator it = _factories.cbegin();
        it != _factories.cend();
        ++it
    ) {
        const std::string& json_key = it->first;
        const ComponentFactory& factory = it->second;

        if (factory.has(registry, entity)) {
            factory.serialize(registry, entity, json[json_key]);
        }
    }

    return;
}

void JsonManager::deserialize_entity(
    entt::registry& registry,
    entt::entity entity,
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

bool JsonManager::is_registered(const std::string& json_key) const {
    return _factories.contains(json_key);
}

std::size_t JsonManager::registered_count() const {
    return _factories.size();
}