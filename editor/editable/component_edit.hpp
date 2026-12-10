#pragma once

#include <entt/entt.hpp>
#include "imgui.h"
#include "ieditable.hpp"

class IComponentEdit{
public:
    virtual ~IComponentEdit() = default;
    virtual void draw(entt::registry&, entt::entity) = 0;
};

template<typename T>
class ComponentEdit: public ClassEdit<T>, public IComponentEdit{
    using ClassEdit<T>::draw_typed;
public:
    ComponentEdit(const std::string& name, bool removable):
        _name(name), _removeable(removable) {}

    void draw(entt::registry& registry, entt::entity entity) final {
        if (!registry.all_of<T>(entity)) return;

        T& component = registry.get<T>(entity);
        EditContext context{registry, entity};

        ImGui::PushID(static_cast<int>(entt::to_integral(entity)));

        if (ImGui::CollapsingHeader(_name.c_str())){
            draw_typed(component, context);

            if (_removeable && ImGui::SmallButton("Remove component")){
                registry.remove<T>(entity);
                return;
            }
        }
        
        ImGui::PopID();
    }

private:
    std::string _name;
    bool _removeable;
};
