#pragma once

#include "data-contract/idata.hpp"
#include <entt/entt.hpp>
#include "json_manager.hpp"

class JsonData: public IData{
private:
    JsonManager& _manager;
public:
    JsonData(JsonManager& manager);
    void save(const entt::registry&, const std::string&) override;
    bool load(entt::registry&, const std::string&) override;
};