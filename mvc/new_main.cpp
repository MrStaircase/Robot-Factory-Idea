#include "application.hpp"
#include "data/json_data.hpp"
#include "draw/sdl_draw.hpp"
#include "editor/editor.hpp"
#include <iostream>

int main(){
    JsonManager json_manager;
    SdlDrawManager sdl_draw_manager;
    SystemManager system_manager;

    JsonData json_data{json_manager};
    SdlDraw sdl_draw{sdl_draw_manager};

    Simulation simulation{system_manager};

#if Editable
    ImguiDraw imgui_draw{sdl_draw};
    Application application{json_data, imgui_draw, simulation};
#else
    Application application{json_data, sdl_draw, simulation};
#endif

    application.run();

    return 0;
}
