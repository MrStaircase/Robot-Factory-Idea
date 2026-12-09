#pragma once

#include <entt/entt.hpp>

class IData{
    public:
    virtual ~IData() = default;
    virtual void save(const entt::registry&, const std::string&) = 0;
    virtual bool load(entt::registry&, const std::string&) = 0;
};