#include "json_data.hpp"
#include "fstream"

JsonData::JsonData(JsonManager& manager): _manager(manager) {}

void JsonData::save(const Registry& registry, const std::string& filename) {
    nlohmann::json data;
    data["entities"] = nlohmann::json::array();

    for (entt::entity entity: registry.get_registry().view<entt::entity>()){
        nlohmann::json json;

        _manager.serialize_entity(registry, entity, json);

        data["entities"].emplace_back(json);
    }

    std::ofstream file(filename);

    file << std::setw(4) << data << std::endl;
}

bool JsonData::load(Registry& registry , const std::string& filename) {
    std::ifstream file(filename);

    if (!file){
        return false;
    }

    nlohmann::json json;
    file >> json;

    for (const nlohmann::json& entityData : json.at("entities")) {
        entt::entity entity = registry.create();

        _manager.deserialize_entity(registry, entity, entityData);
    }

    return true;
}
