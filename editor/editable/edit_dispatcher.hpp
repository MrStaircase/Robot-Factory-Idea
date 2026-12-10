#pragma once

#include "class_edit.hpp"
#include <map>
#include <typeindex>
#include <memory>

namespace{

    template <typename T>
    std::type_index type_of()
    {
        return std::type_index(typeid(T));
    }

    template <typename T>
    std::type_index type_of(const T& value)
    {
        return std::type_index(typeid(value));
    }

}

template<typename Base>
class EditDispatcher{
    using Map = std::unordered_map<
        std::type_index,
        std::unique_ptr<IClassEdit<Base>>
    >;
public:
    template<typename Derived, typename EditT>
    void add(){
        static_assert(std::is_base_of_v<ClassEdit<Derived, Base>, EditT>,
            "EditT does not derive from ClassEdit<Derived, Base>, "
            "so it was not written for Derived");
        _edits.insert_or_assign(
            std::type_index(typeid(Derived)),
            std::make_unique<EditT>()
        );
    }

    bool draw(Base& value, EditContext& context){
        typename Map::iterator found = _edits.find(type_of(value));
        if (found == _edits.end()){
            return false;
        }
        found->second->draw(value, context);
        return true;
    }

private:
    Map _edits;
};