#pragma once

#include "data-contract/idata.hpp"
#include "registry.hpp"
#include "json_manager.hpp"

class JsonData: public IData{
private:
    JsonManager& _manager;
public:
    JsonData(JsonManager& manager);
    void save(const Registry&, const std::string&) override;
    bool load(Registry&, const std::string&) override;
};