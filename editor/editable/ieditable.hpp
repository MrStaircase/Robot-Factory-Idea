#pragma once

#include <entt/entt.hpp>

struct EditContext{
    entt::registry& registry;
    entt::entity entity;
};

template<typename Base>
class IClassEdit{
public:
    virtual ~IClassEdit() = default;
    virtual void draw(Base& value, EditContext& context) = 0;
};

template<typename Derived, typename Base = Derived>
class ClassEdit: public IClassEdit<Base>{
    static_assert(requires(Base& base) { static_cast<Derived&>(base); },
        "ClassEdit<Derived, Base>: Base& cannot be static_cast to Derived&, "
        "so Derived is neither Base nor a class derived from it");
public:
    void draw(Base& value, EditContext& context) final {
        draw_typed(static_cast<Derived&>(value), context);
    }

protected:
    virtual void draw_typed(Derived& value, EditContext& context) = 0;
};

class IEditable{
public:
    virtual void draw(entt::registry&, entt::entity) = 0;
};

