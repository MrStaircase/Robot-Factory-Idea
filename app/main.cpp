#include "application.hpp"
#include "system/system_manager.hpp"
#include "json_data.hpp"
#include "sdl_draw.hpp"

#if EDIT_MODE
    #include "editor.hpp"
#endif

int main(){
    JsonManager json_manager;
    SdlDrawManager sdl_draw_manager;
    SystemManager system_manager;

    JsonData json_data{json_manager};
    SdlDraw sdl_draw{sdl_draw_manager};

    Simulation simulation{system_manager};

#if EDIT_MODE
    ImguiDraw imgui_draw{sdl_draw};
    Application application{json_data, imgui_draw, simulation};
#else
    Application application{json_data, sdl_draw, simulation};
#endif

    application.run();

    return 0;
}
